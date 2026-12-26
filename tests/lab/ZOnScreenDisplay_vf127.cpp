// Differential test: ZOnScreenDisplay_vf127 (0x00561950) against the original code. Lab v2: the two direct callees are mocked:
//   0x00561970  __thiscall(this), no stack args, plain RET (the destructor body): logs `this`, writes a scripted dword over the object's first dword (like the real destructor's vtable reset)
//               and returns a random EAX (the original returns `this` regardless)
//   0x0043EE40  __cdecl(this) (the caller pops its one argument): logs the argument and returns a random EAX (ignored)
// The flag argument has random upper bits (only bit 0 may matter) and bit 0 set about half of the time, so the "free" call is both taken and skipped. Full EAX is compared (= this).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf127.cpp"

namespace {
uint32_t __fastcall ZOSD_vf127_M561970(void* self, void*) {
    lab::rec(0x00561970, self);
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl ZOSD_vf127_M43EE40(void* p) {
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00561950, 30, ZOnScreenDisplay_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);   // RET 4; EAX = this
    const Fn original = (Fn)0x00561950;
    lab::CallMocks cm;
    cm.mock(0x00561970, (void*)&ZOSD_vf127_M561970);
    cm.mock(0x0043EE40, (void*)&ZOSD_vf127_M43EE40);
    cm.sites({0x00561953, 0x00561960});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();
        if (i & 1) flags |= 1u; else flags &= ~1u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZOnScreenDisplay_vf127(self, nullptr, flags); });
    }
}
