// The desktop's keyboard layout on Wayland. Programs aren't told it there, but XWayland has a copy that can be read.
#pragma once

#include <memory>

namespace platform {

class WaylandLayout {
public:
    static std::unique_ptr<WaylandLayout> open();   // null without XWayland
    ~WaylandLayout();

    void read();   // again, in case the layout was changed
    // The key (Linux KEY_* code) that types this keysym, and with which of Shift and AltGr. False if none does.
    struct Key { int code = 0; bool shift = false, altGr = false; };
    bool find(unsigned long keysym, Key* key) const;
    int altGrCode() const;

private:
    struct Impl;
    explicit WaylandLayout(std::unique_ptr<Impl> i);
    std::unique_ptr<Impl> d;
};

}  // namespace platform
