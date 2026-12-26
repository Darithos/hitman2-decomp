// Differential test: FUN_005d5f40 (0x005D5F40, __thiscall, eight stack arguments, RET 0x20) against the original code. Both callees are mocked:
//  * 0x005D60A0 (string constructor, __thiscall, two stack arguments, RET 8; ECX = the 12-byte buffer on the STACK; site 0x005D5F79): the mock logs its first argument (a1) and whether the second
//    argument points at a cell that holds ECX (the original stores the buffer address into its caller's 8th argument slot, the reimplementation into a local: same content), writes three scripted
//    dwords into the buffer and returns the buffer pointer like the real one. It logs neither ECX nor the pointer itself (stack addresses differ between the two runs).
//  * 0x005E4DE0 (__thiscall, TEN stack dwords, RET 0x28: the 12-byte string by value, then a2..a8; site 0x005D5F86): logs ECX (= [[[this+0xc]+4]]) and all ten; returns a random full EAX.
// EAX = the result of the last call is compared in full; the original's own call to 0x005D60A0 happens first (call log order).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5f40.cpp"

namespace {
uint32_t __fastcall M60A0_5f40(void* self, void* /*edx*/, uint32_t a1, const uint32_t* cell) {
    lab::rec(0x005D60A0, nullptr, a1, (uint32_t)(*cell == (uint32_t)(uintptr_t)self));
    for (unsigned i = 0; i < 3; ++i) lab::put32(self, 4 * i, lab::ret32());
    return (uint32_t)(uintptr_t)self;
}
} // namespace

LAB_TEST(0x005D5F40, 79, FUN_005d5f40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D5F40;
    lab::CallMocks cm;
    cm.mock(0x005D60A0, (void*)&M60A0_5f40);
    cm.mock(0x005E4DE0, (void*)&lab::MockU32<0x005E4DE0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005D5F79, 0x005D5F86});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t A[0x20];
    alignas(16) uint8_t B[0x20];
    alignas(16) uint8_t C[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    sc.add(C, sizeof C);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        lab::fill(c.rng, C, sizeof C);
        lab::putp(self, 0xC, A);
        lab::putp(A, 4, B);
        lab::putp(B, 0, C);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32(), a8 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6, a7, a8); },
                  [&] { return h2::impl::FUN_005d5f40(self, nullptr, reinterpret_cast<const char*>(static_cast<uintptr_t>(a1)), a2, a3, a4, a5, a6, a7, a8); });
    }
}
