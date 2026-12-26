// Differential test: ZMoveOnSpline_vf128 (0x005925A0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) read THREE times by the original (at the start, again
// after the vf170 call, and once on the other path). Direct call 0x005971F0 (__thiscall, no stack args) is mocked with AL = 0/1 and junk in bits 8..31 (the original tests only AL). `this` has a mock
// vtable with slot 170: it logs and, half of the time, re-points the global g_pSysInterface at a second system block `alt` (via Scene::setG) so the re-read after the call is observable: EAX
// carries the pointer's bits 8..31, and this+0xC0 receives alt+0x34. this+0xC0 is set to (frame - 1) in a third of the cases (the equality branch).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_vf128.cpp"

namespace {
lab::Scene* g_sc = nullptr;
uint8_t* g_alt = nullptr;
uint32_t __fastcall Slot170(void* self, void*) {
    lab::rec(170, self);
    const uint32_t r = lab::ret32();
    if (r & 1) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_alt)));
    return lab::ret32();
}
}

LAB_TEST(0x005925A0, 82, ZMoveOnSpline_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005925A0;
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t sub[0x80];
    alignas(16) uint8_t alt[0x100];
    lab::CallMocks cm;
    cm.mock(0x005971F0, (void*)&lab::MockBool<0x005971F0>::fn);
    cm.sites({0x005925BA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt;
    selfVt.set(170, (void*)&Slot170);
    lab::SysIf sys;
    lab::Scene sc;
    g_sc = &sc;
    g_alt = alt;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    sc.add(alt, sizeof alt);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        lab::fill(c.rng, alt, sizeof alt);
        sys.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                       // the mock of the call re-points the global: put it back for every case
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 0x5C, sub);
        if (c.rng.below(3) == 0) lab::put32(self, 0xC0, lab::get32(sys.blk, 0x34) - 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZMoveOnSpline_vf128(self, nullptr); });
    }
    g_sc = nullptr;
}
