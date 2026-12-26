// Differential test: FUN_00484ba0 (0x00484BA0, `mov eax,[esp+4] ; mov [ecx+8],eax ; ret 4`) against the original. EAX = the argument (compared in full); [this+8] = the argument.
#include "lab.h"
#include "../../src/engine/FUN_00484ba0.cpp"

LAB_TEST(0x00484BA0, 10, FUN_00484ba0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00484BA0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00484ba0(self, nullptr, a); });
    }
}
