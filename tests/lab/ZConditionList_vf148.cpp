// Differential test: ZConditionList_vf148 (0x0046E560) against the original code. Virtual slot 147 is mocked (it writes the caller's one-dword local through a pointer);
// global fixture 0x006AB7F8 (8 bytes, written). The mock logs the local's value BY VALUE (its address differs between the two runs).
#include "lab.h"
#include "../../src/engine/ZConditionList_vf148.cpp"

namespace {
uint32_t __fastcall M147(void* self, void*, uint32_t* out, uint32_t a, uint32_t b) {      // __thiscall, 3 stack args (RET 0xC)
    lab::rec(147, self, a, b, *out);                                // the original initialises the local to 0 before the call
    if (lab::ret32() & 1) *out = lab::ret32();                      // about half of the time the callee fills the local in
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046E560, 55, ZConditionList_vf148) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046E560;
    lab::MockVT vt;
    vt.set(147, (void*)&M147);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006AB7F8, 8);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZConditionList_vf148(self, nullptr, a, b); });
    }
}
