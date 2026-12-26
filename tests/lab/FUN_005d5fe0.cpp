// Differential test: FUN_005d5fe0 (0x005D5FE0, __thiscall, five arguments, RET 0x14) against the original code. Both callees are mocked:
//  * 0x005D60A0 (string constructor, __thiscall, two stack arguments, RET 8; ECX = the 12-byte frame buffer on the STACK): the mock logs its first argument (a1), writes three scripted dwords into
//    the buffer and returns the buffer pointer like the real one. It logs neither ECX nor the second argument (stack addresses differ between the two runs); the three scripted dwords come back
//    through the next call, so a wrong buffer or a wrong by-value copy shows there.
//  * 0x005E5290 (__thiscall, SEVEN stack dwords, RET 0x1C: the 12-byte string by value, then a2..a5): logs ECX (= [[[this+0xc]+4]]) and all seven; returns a random full EAX.
// EAX = the result of the last call is compared in full; the original's own call to FUN_005d60A0 happens first (call log order).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5fe0.cpp"

namespace {
uint32_t __fastcall M60A0(void* self, void* /*edx*/, uint32_t a1, uint32_t /*a2: the address of a stack slot*/) {
    lab::rec(0x005D60A0, nullptr, a1);
    for (unsigned i = 0; i < 3; ++i) lab::put32(self, 4 * i, lab::ret32());
    return (uint32_t)(uintptr_t)self;
}
} // namespace

LAB_TEST(0x005D5FE0, 64, FUN_005d5fe0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D5FE0;
    lab::CallMocks cm;
    cm.mock(0x005D60A0, (void*)&M60A0);
    cm.mock(0x005E5290, (void*)&lab::MockU32<0x005E5290, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005D600A, 0x005D6017});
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
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::FUN_005d5fe0(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
