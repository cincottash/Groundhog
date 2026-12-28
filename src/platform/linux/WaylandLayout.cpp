#include "WaylandLayout.h"

#include <QByteArray>

#include <X11/XKBlib.h>
#include <X11/Xlib.h>
#include <X11/extensions/XInput2.h>
#include <X11/keysym.h>
#include <linux/input-event-codes.h>

namespace platform {

struct WaylandLayout::Impl {
    Display* x = nullptr;
    XkbDescPtr map = nullptr;
    int group = 0;
};

WaylandLayout::WaylandLayout(std::unique_ptr<Impl> i) : d(std::move(i)) {}

WaylandLayout::~WaylandLayout()
{
    if (d->map) XkbFreeKeyboard(d->map, 0, True);
    XCloseDisplay(d->x);
}

std::unique_ptr<WaylandLayout> WaylandLayout::open()
{
    Display* x = XOpenDisplay(nullptr);
    if (!x) return nullptr;
    auto i = std::make_unique<Impl>();
    i->x = x;
    std::unique_ptr<WaylandLayout> l(new WaylandLayout(std::move(i)));
    l->read();
    return l;
}

void WaylandLayout::read()
{
    // XWayland's own keyboard has the desktop's layout; the main one takes over that of the last keyboard used
    unsigned id = 0;
    int n = 0;
    XIDeviceInfo* all = XIQueryDevice(d->x, XIAllDevices, &n);
    for (int i = 0; i < n && !id; ++i)
        if (all[i].use == XISlaveKeyboard && QByteArray(all[i].name).startsWith("xwayland-keyboard")) id = unsigned(all[i].deviceid);
    if (all) XIFreeDeviceInfo(all);
    if (d->map) XkbFreeKeyboard(d->map, 0, True);
    d->map = id ? XkbGetMap(d->x, XkbKeyTypesMask | XkbKeySymsMask, id) : nullptr;
    XkbStateRec state{};
    d->group = id && XkbGetState(d->x, id, &state) == Success ? state.group : 0;
}

bool WaylandLayout::find(unsigned long ks, Key* key) const
{
    if (!d->map || !ks) return false;
    for (int level = 0; level < 4; ++level)
        for (int kc = d->map->min_key_code; kc <= d->map->max_key_code; ++kc) {
            const int groups = XkbKeyNumGroups(d->map, kc);
            if (!groups) continue;
            const int g = d->group % groups;
            if (level >= XkbKeyGroupWidth(d->map, kc, g) || XkbKeySymEntry(d->map, kc, level, g) != ks) continue;
            *key = {kc - 8, bool(level & 1), bool(level & 2)};   // X key codes are Linux ones plus 8
            return true;
        }
    return false;
}

int WaylandLayout::altGrCode() const
{
    Key k;
    return find(XK_ISO_Level3_Shift, &k) ? k.code : KEY_RIGHTALT;
}

}  // namespace platform
