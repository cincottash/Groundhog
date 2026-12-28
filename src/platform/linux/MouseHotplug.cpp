// Works around a crash in Qt's X11 code (6.8 to 6.10 and newer): when a mouse is added, Qt looks up the pointer it
// belongs to and uses the answer unchecked. A mouse that is gone again by then belongs to none, and the app crashes.
// It happens under XWayland when the app is held up for a moment while a mouse is plugged in and out.
#include <QAbstractNativeEventFilter>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QSet>

#include <X11/Xlib.h>
#include <X11/extensions/XI2proto.h>
#include <X11/extensions/XInput2.h>

namespace {

class MouseHotplug : public QAbstractNativeEventFilter {
public:
    MouseHotplug(Display* d, int xinput) : m_d(d), m_xinput(xinput) {}

    bool nativeEventFilter(const QByteArray& type, void* message, qintptr*) override
    {
        if (type != "xcb_generic_event_t") return false;
        auto* e = static_cast<xXIGenericDeviceEvent*>(message);
        if ((e->type & 0x7f) != GenericEvent || e->extension != m_xinput) return false;
        if (e->evtype == XI_DeviceChanged) {
            const auto* c = static_cast<const xXIDeviceChangedEvent*>(message);
            if (c->reason != XIDeviceChange || !belongsToNone(c->sourceid)) return false;
            m_skipped.insert(c->sourceid);
            return true;
        }
        if (e->evtype == XI_HierarchyChanged && m_skipped.removeIf([this](int id) { return !belongsToNone(id); }) > 0) {
            // Qt looks for new mice only when one is added, not when a skipped one is back: tell it to look
            static_cast<xXIHierarchyEvent*>(message)->flags |= XISlaveAdded;
        }
        return false;
    }

private:
    bool belongsToNone(int id) const
    {
        int n = 0;
        XIDeviceInfo* all = XIQueryDevice(m_d, XIAllDevices, &n);
        bool found = false;
        for (int i = 0; i < n && !found; ++i) found = all[i].deviceid == id && all[i].use != XIFloatingSlave;
        if (all) XIFreeDeviceInfo(all);
        return !found;
    }

    Display* m_d;
    int m_xinput;
    QSet<int> m_skipped;
};

void install()
{
    const auto* x11 = qGuiApp ? qGuiApp->nativeInterface<QNativeInterface::QX11Application>() : nullptr;
    Display* d = x11 ? x11->display() : nullptr;
    int opcode = 0, event = 0, error = 0;
    if (!d || !XQueryExtension(d, "XInputExtension", &opcode, &event, &error)) return;
    static MouseHotplug filter(d, opcode);
    qApp->installNativeEventFilter(&filter);
}

}  // namespace

Q_COREAPP_STARTUP_FUNCTION(install)
