// Differential test: ZActor_vf048 (0x004654A0) against the original code. Lab v2: the direct call 0x0043D200 (thiscall thunk, 1 stack arg, RET 4) is mocked at both
// call sites. Only the low byte of the argument is tested (the rest is junk); EAX is compared in full (callee result / 0 / vf338 result). The mock sometimes rewrites
// this+0x557 (the original reads it AFTER the call).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf048.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M43D200(void* self, void*, uint32_t arg) {
    lab::rec(0x0043D200, self, arg);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self, 0x557, (r & 4) ? 0u : lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004654A0, 53, ZActor_vf048) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004654A0;
    lab::MockVT vt;
    vt.set(338, (void*)&lab::MockU32<338>::fn);                                  // 0x548: full EAX result
    lab::CallMocks cm;
    cm.mock(0x0043D200, (void*)&M43D200);
    cm.sites({0x004654AD, 0x004654B8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    g_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x557, 0);
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(4)) {                                                // low byte zero / non-zero, upper bytes random
            case 0: flag &= 0xFFFFFF00u; break;
            case 1: flag = 0; break;
            case 2: flag = (flag & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZActor_vf048(self, nullptr, flag); });
    }
}
