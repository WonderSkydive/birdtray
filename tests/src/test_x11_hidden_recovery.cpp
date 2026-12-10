#include <QCoreApplication>
#include <QTimer>
#include <QX11Info>
#include <QRegExp>
#include <QList>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#define private public
#include "windowtools_x11.h"
#undef private

static int mapState = IsViewable;
static bool minimized = false;
static bool valid = true;
static Screen screen;
static _XPrivDisplay fakeDisplay;

extern "C" Display *__wrap__ZN8QX11Info7displayEv() {
    return reinterpret_cast<Display *>(fakeDisplay);
}
extern "C" int __wrap_XGetWindowAttributes(Display *, Window, XWindowAttributes *attributes) {
    attributes->map_state = mapState;
    return valid;
}
extern "C" Atom __wrap_XInternAtom(Display *, const char *name, Bool) {
    if (!std::strcmp(name, "_NET_WM_STATE_HIDDEN")) return 2;
    if (!std::strcmp(name, "_NET_ACTIVE_WINDOW")) return 3;
    return 1;
}
extern "C" int __wrap_XGetWindowProperty(Display *, Window, Atom property,
        long, long, Bool, Atom, Atom *type, int *format,
        unsigned long *count, unsigned long *remaining, unsigned char **data) {
    *type = XA_ATOM;
    *format = 32;
    *remaining = 0;
    *count = property == 3 || minimized ? 1 : 0;
    auto values = static_cast<Atom *>(std::calloc(1, sizeof(Atom)));
    *values = property == 3 ? 99 : 2;
    *data = reinterpret_cast<unsigned char *>(values);
    return Success;
}
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    fakeDisplay = static_cast<_XPrivDisplay>(std::calloc(1, sizeof(*fakeDisplay)));
    fakeDisplay->screens = &screen;
    screen.root = 1;
    WindowTools_X11 window;
    window.mWindowStateTimer.stop();
    window.mWinId = 42;
    int shown = 0;
    QObject::connect(&window, &WindowTools::onWindowShown, [&] { ++shown; });
    int failures = 0;
    auto check = [&](bool ok, const char *name) {
        std::printf("%s: %s\n", ok ? "PASS" : "FAIL", name);
        failures += !ok;
    };
    window.mHiddenStateCounter = 2;
    mapState = IsUnmapped;
    check(window.isHidden() && shown == 0, "withdrawn window keeps hidden state");
    mapState = IsViewable;
    minimized = true;
    check(window.isHidden() && shown == 0, "minimization transition keeps hidden state");
    minimized = false;
    check(!window.isHidden() && window.mHiddenStateCounter == 0 && shown == 1,
          "external restoration resets stale hidden state");
    minimized = true;
    mapState = IsUnmapped;
    check(!window.isHidden() && window.mHiddenStateCounter == 0,
          "subsequent minimization is eligible for automatic hiding");
    window.mHiddenStateCounter = 1;
    check(!window.isHidden() && window.mHiddenStateCounter == 1,
          "pending hide is preserved");
    std::free(fakeDisplay);
    return failures ? 1 : 0;
}
