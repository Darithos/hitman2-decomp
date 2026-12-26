// Differential test: FUN_005c8d80 (0x005C8D80, store src at this+0x14, FPU-copy the float [src+0x10] to [this+0x10], then tail-jump to 0x005C9130 with src+4) against the original code. __thiscall, one stack
// argument (RET 4). 0x005C9130 (__thiscall, one stack argument, RET 4) is mocked at the jmp site 0x005C8D94; it logs ECX and the (src+4) argument and returns a random EAX which is the EAX at the ret (compared
// in full). The float at src+0x10 is driven through special patterns (signalling NaNs included: FLD quiets them); src is a separate block, or aliases the object (src = this+4: [src+0x10] is the just-stored +0x14)
// so the order store-then-FLD is observable. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c8d80.cpp"

LAB_TEST(0x005C8D80, 25, FUN_005c8d80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C8D80;
    lab::CallMocks cm;
    cm.mock(0x005C9130, (void*)&lab::MockU32<0x005C9130, uint32_t>::fn);
    cm.sites({0x005C8D94});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t src[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::put32(src, 0x10, lab::specialF32(c.rng));
        uint32_t arg = (uint32_t)(uintptr_t)src;
        if (c.rng.below(5) == 0) arg = (uint32_t)(uintptr_t)(self + 4);
        else if (c.rng.below(8) == 0) lab::put32(self, 0x10, lab::specialF32(c.rng));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005c8d80(self, nullptr, arg); });
    }
}
