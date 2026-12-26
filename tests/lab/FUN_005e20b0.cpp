// Differential test: FUN_005e20b0 (0x005E20B0, __thiscall (this, a0, a1), RET 8). Callees: 0x005E12B0 (__thiscall, two stack arguments, mocked at its call site; logs ECX and both arguments) and
// a0's vf20 (call [vt+0x50], ONE stack argument = the ADDRESS of the argument slot a1: the mock logs the slot's VALUE (the addresses differ between the two runs), and about half of the time overwrites
// it with a pointer to another string). The string at the final pointer is copied into this+0x24; EAX = the pointer one past the NUL is compared in full, the destination via the Scene.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e20b0.cpp"

namespace {
uint8_t* g_strB = nullptr;
uint32_t __fastcall M20(void* self, void*, uint32_t* slot) {
    lab::rec(20, self, *slot);
    const uint32_t r = lab::ret32();
    if (r & 1) *slot = (uint32_t)(uintptr_t)g_strB;
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005E20B0, 61, FUN_005e20b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E20B0;
    lab::CallMocks cm;
    cm.mock(0x005E12B0, (void*)&lab::MockU32<0x005E12B0, void*, uint32_t>::fn);
    cm.sites({0x005E20BE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(20, (void*)&M20);
    alignas(16) uint8_t self[0x100], a0obj[0x20], strA[0x40], strB[0x40];
    g_strB = strB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a0obj, sizeof a0obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a0obj, sizeof a0obj);
        lab::fill(c.rng, strA, sizeof strA);
        lab::fill(c.rng, strB, sizeof strB);
        lab::putp(a0obj, 0, vt.slot);
        strA[c.rng.below(0x30)] = 0;                    // the terminator: length 0..0x2F
        strB[c.rng.below(0x30)] = 0;
        if (c.rng.below(8) == 0) strA[0] = 0;           // empty strings (the loop body runs once)
        if (c.rng.below(8) == 0) strB[0] = 0;
        const uint32_t a1 = (uint32_t)(uintptr_t)strA;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0obj, a1); }, [&] { return h2::impl::FUN_005e20b0(self, nullptr, a0obj, a1); });
    }
}
