#include "UinputInjector.h"
#include "LinuxKeys.h"
#include "core/Tr.h"

#include <QCursor>
#include <QFile>
#include <QGuiApplication>
#include <QHash>
#include <QScreen>

#include <cstring>
#include <filesystem>

#include <fcntl.h>
#include <linux/uinput.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <unistd.h>

#include <X11/keysym.h>

namespace platform {

namespace {
// Under XWayland positions are real pixels, but Qt divides a screen's size by the display scaling: undo that. On
// Wayland itself Qt's sizes already are the compositor's coordinates.
qreal scaleOf(const QScreen* s)
{
    return QGuiApplication::platformName() == QLatin1String("xcb") ? s->devicePixelRatio() : 1.0;
}

QRect realRect(const QScreen* s) { return QRect(s->geometry().topLeft(), s->geometry().size() * scaleOf(s)); }

QPoint pointerPosition()
{
    const QPoint p = QCursor::pos();
    for (const QScreen* s : QGuiApplication::screens())
        if (const QRect g = s->geometry(); g.contains(p)) return g.topLeft() + (p - g.topLeft()) * scaleOf(s);
    return p;
}

// Waits until the system has registered the new device; desktops open it only then
void waitForDevice(int fd)
{
    char name[64] = {};
    if (ioctl(fd, UI_GET_SYSNAME(sizeof name), name) >= 0 && QFile::exists(QStringLiteral("/run/udev/data"))) {
        for (int ms = 0; ms < 3000; ms += 20) {
            std::error_code e;
            for (const auto& f : std::filesystem::directory_iterator(std::string("/sys/devices/virtual/input/") + name, e)) {
                const std::string event = f.path().filename().string();
                struct stat st{};
                if (event.rfind("event", 0) != 0 || ::stat(("/dev/input/" + event).c_str(), &st) != 0) continue;
                if (QFile::exists(QStringLiteral("/run/udev/data/c%1:%2").arg(major(st.st_rdev)).arg(minor(st.st_rdev)))) {
                    usleep(300000);   // and a moment for the desktop
                    return;
                }
            }
            usleep(20000);
        }
    }
    usleep(300000);
}
}  // namespace

std::unique_ptr<UinputInjector> UinputInjector::create(QString* whyNot)
{
    const int fd = ::open("/dev/uinput", O_WRONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) {
        if (whyNot) *whyNot = T("no access to /dev/uinput (%1)").arg(QString::fromLocal8Bit(strerror(errno)));
        return nullptr;
    }
    // The whole desktop in compositor coordinates: the absolute mouse maps its range onto it.
    QRect desk;
    for (const QScreen* s : QGuiApplication::screens()) desk = desk.united(realRect(s));
    if (desk.isEmpty()) desk = QRect(0, 0, 1920, 1080);

    bool ok = ioctl(fd, UI_SET_EVBIT, EV_KEY) == 0 && ioctl(fd, UI_SET_EVBIT, EV_SYN) == 0;
    for (int k = 1; k < 249; ++k) ok &= ioctl(fd, UI_SET_KEYBIT, k) == 0;                 // keyboard keys
    for (int b = BTN_LEFT; b <= BTN_TASK; ++b) ok &= ioctl(fd, UI_SET_KEYBIT, b) == 0;    // mouse buttons
    ok &= ioctl(fd, UI_SET_EVBIT, EV_REL) == 0 && ioctl(fd, UI_SET_RELBIT, REL_WHEEL) == 0 && ioctl(fd, UI_SET_RELBIT, REL_HWHEEL) == 0;
    ok &= ioctl(fd, UI_SET_EVBIT, EV_ABS) == 0 && ioctl(fd, UI_SET_ABSBIT, ABS_X) == 0 && ioctl(fd, UI_SET_ABSBIT, ABS_Y) == 0;
    uinput_abs_setup ax{}, ay{};
    ax.code = ABS_X;
    ax.absinfo.maximum = desk.width() - 1;
    ay.code = ABS_Y;
    ay.absinfo.maximum = desk.height() - 1;
    ok &= ioctl(fd, UI_ABS_SETUP, &ax) == 0 && ioctl(fd, UI_ABS_SETUP, &ay) == 0;
    uinput_setup us{};
    us.id.bustype = BUS_VIRTUAL;
    us.id.vendor = 0x4748;   // "GH"
    us.id.product = 0x0001;
    std::strncpy(us.name, APP_NAME " virtual input", UINPUT_MAX_NAME_SIZE - 1);
    ok &= ioctl(fd, UI_DEV_SETUP, &us) == 0 && ioctl(fd, UI_DEV_CREATE) == 0;
    if (!ok) {
        if (whyNot) *whyNot = T("couldn't create the virtual input device (%1)").arg(QString::fromLocal8Bit(strerror(errno)));
        ::close(fd);
        return nullptr;
    }
    waitForDevice(fd);
    return std::unique_ptr<UinputInjector>(new UinputInjector(fd, desk));
}

UinputInjector::UinputInjector(int fd, QRect desktop) : m_fd(fd), m_desktop(desktop), m_last(pointerPosition())
{
    if (QGuiApplication::platformName() == QLatin1String("xcb")) m_layout = WaylandLayout::open();
}

UinputInjector::~UinputInjector()
{
    ioctl(m_fd, UI_DEV_DESTROY);
    ::close(m_fd);
}

void UinputInjector::send(int type, int code, int value)
{
    input_event ev{};
    ev.type = type;
    ev.code = code;
    ev.value = value;
    if (::write(m_fd, &ev, sizeof ev) != sizeof ev) problem(T("The virtual input device stopped accepting input."));
}

void UinputInjector::sync() { send(EV_SYN, SYN_REPORT, 0); }

void UinputInjector::problem(const QString& p)
{
    if (m_problem.isEmpty()) m_problem = p;
}

QPoint UinputInjector::cursor()
{
    // Wayland doesn't tell programs where the pointer is; the last position we set is the best we know.
    QMutexLocker l(&m_mx);
    return m_last;
}

void UinputInjector::moveTo(QPoint p)
{
    QMutexLocker l(&m_mx);
    send(EV_ABS, ABS_X, qBound(0, p.x() - m_desktop.x(), m_desktop.width() - 1));
    send(EV_ABS, ABS_Y, qBound(0, p.y() - m_desktop.y(), m_desktop.height() - 1));
    sync();
    m_last = p;
}

void UinputInjector::button(core::MouseButton b, bool down)
{
    static const int kMap[] = {BTN_LEFT, BTN_RIGHT, BTN_MIDDLE, BTN_SIDE, BTN_EXTRA};
    QMutexLocker l(&m_mx);
    send(EV_KEY, kMap[int(b)], down ? 1 : 0);
    sync();
}

void UinputInjector::wheel(int notches, bool horizontal)
{
    QMutexLocker l(&m_mx);
    send(EV_REL, horizontal ? REL_HWHEEL : REL_WHEEL, notches);
    sync();
}

bool UinputInjector::key(const QString& name, bool down)
{
    QMutexLocker l(&m_mx);
    int code = 0;
    if (name == QLatin1String("AltGr")) {
        code = m_layout ? m_layout->altGrCode() : KEY_RIGHTALT;
    } else {
        // Letters, digits and signs sit on other keys in other layouts
        WaylandLayout::Key k;
        if (name.size() == 1 && m_layout && m_layout->find(lnx::keysymFromName(name), &k)) code = k.code;
        else code = lnx::evdevFromName(name);
    }
    if (!code) return false;
    send(EV_KEY, code, down ? 1 : 0);
    sync();
    return true;
}

void UinputInjector::typeText(const QString& ch)
{
    // uinput sends physical keys; which character they type depends on the keyboard layout. XWayland knows it;
    // without XWayland the US layout is assumed. Characters that aren't on the layout can't be typed this way.
    const QList<uint> cps = ch.toUcs4();
    if (cps.size() == 1 && m_layout) {
        QMutexLocker l(&m_mx);
        WaylandLayout::Key k, accent;
        if (m_layout->find(lnx::keysymFromChar(cps.first()), &k)) return tap(k);
        // é as ´ and then e, where the layout has the accent as a key of its own
        static const QHash<char16_t, unsigned long> dead = {{0x300, XK_dead_grave}, {0x301, XK_dead_acute}, {0x302, XK_dead_circumflex},
            {0x303, XK_dead_tilde}, {0x308, XK_dead_diaeresis}, {0x30a, XK_dead_abovering}, {0x30c, XK_dead_caron}, {0x327, XK_dead_cedilla}};
        const QString parts = ch.normalized(QString::NormalizationForm_D);
        if (parts.size() == 2 && dead.contains(parts.at(1).unicode()) && m_layout->find(dead.value(parts.at(1).unicode()), &accent)
            && m_layout->find(lnx::keysymFromChar(parts.at(0).unicode()), &k)) {
            tap(accent);
            return tap(k);
        }
        return problem(T("On Wayland only characters of the keyboard layout can be typed; “%1” was skipped.").arg(ch));
    }
    int code = 0;
    bool shift = false;
    if (cps.size() != 1 || cps.first() > 0x7e || !lnx::evdevFromAscii(char(cps.first()), &code, &shift)) {
        QMutexLocker l(&m_mx);
        problem(T("On Wayland only characters of the keyboard layout can be typed; “%1” was skipped.").arg(ch));
        return;
    }
    QMutexLocker l(&m_mx);
    tap({code, shift, false});
}

// m_mx held
void UinputInjector::tap(const WaylandLayout::Key& k)
{
    const int altGr = k.altGr && m_layout ? m_layout->altGrCode() : 0;
    if (altGr) { send(EV_KEY, altGr, 1); sync(); }
    if (k.shift) { send(EV_KEY, KEY_LEFTSHIFT, 1); sync(); }
    send(EV_KEY, k.code, 1);
    sync();
    send(EV_KEY, k.code, 0);
    sync();
    if (k.shift) { send(EV_KEY, KEY_LEFTSHIFT, 0); sync(); }
    if (altGr) { send(EV_KEY, altGr, 0); sync(); }
}

// Called when a playback starts (true) and ends (false)
void UinputInjector::setPreciseTiming(bool on)
{
    QMutexLocker l(&m_mx);
    if (on && m_layout) m_layout->read();
}

bool UinputInjector::focusWindow(const QString&, const QString&, core::TitleMatch)
{
    QMutexLocker l(&m_mx);
    problem(T("On Wayland, programs can't bring other windows to the front: “Window focus” steps were skipped. "
                           "Make sure the right window is in front before playing."));
    return true;
}

QPoint UinputInjector::activeWindowOrigin()
{
    QMutexLocker l(&m_mx);
    problem(T("On Wayland, window positions aren't available: positions “relative to the window” were used as screen positions."));
    return {};
}

QString UinputInjector::pixelColor(QPoint)
{
    QMutexLocker l(&m_mx);
    problem(T("On Wayland, programs can't read the screen: “Wait for pixel color” steps time out."));
    return {};
}

bool UinputInjector::isKeyDown(const QString&)
{
    QMutexLocker l(&m_mx);
    problem(T("On Wayland, “Wait for key” can't see key presses: those steps time out."));
    return false;
}

QString UinputInjector::takeProblem()
{
    QMutexLocker l(&m_mx);
    QString p = m_problem;
    m_problem.clear();
    return p;
}

}  // namespace platform
