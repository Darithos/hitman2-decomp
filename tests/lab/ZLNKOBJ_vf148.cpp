// Differential test: ZLNKOBJ_vf148 (0x0047FCB0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the
// mocked GeomRefToPtr 0x00424330). Mocked: 0x00424330 (three call sites; returns null or a mock object) and the virtual method vf127 (index 127, one argument; a full random EAX,
// logs this + argument). The fields +0xF9/+0xFD/+0x101 are set / zero in every combination and the flags argument covers each bit combination of 0x30 plus random high bits (only
// the low byte is read: bit patterns above bit 7 must not matter).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf148.cpp"

namespace {
uint32_t __fastcall M127(void* self, void*, uint32_t a) {
    lab::rec(127, self, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047FCB0, 224, ZLNKOBJ_vf148) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);                    // EAX = 0 or the result of vf127
    const Fn original = (Fn)0x0047FCB0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);              // __thiscall(engine, ref), RET 4: a pointer from g_retPtrs (or null)
    cm.sites({0x0047FCF2, 0x0047FD34, 0x0047FD6D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(127, (void*)&M127);
    alignas(16) uint8_t self[0x110];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, objA, objB, objA};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        const uint32_t k = c.rng.below(8);                                           // which references are set (0 = none)
        lab::put32(self, 0xF9, (k & 1) ? (c.rng.u32() | 1u) : 0u);
        lab::put32(self, 0xFD, (k & 2) ? (c.rng.u32() | 1u) : 0u);
        lab::put32(self, 0x101, (k & 4) ? (c.rng.u32() | 1u) : 0u);
        const uint32_t a1 = c.rng.u32();
        const uint32_t f = (c.rng.u32() & ~0xFFu) | (c.rng.below(4) << 4) | (c.rng.u32() & 0xCu) | (c.rng.coin() ? (c.rng.u32() & 3u) : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, f); }, [&] { return h2::impl::ZLNKOBJ_vf148(self, nullptr, a1, f); });
    }
}
