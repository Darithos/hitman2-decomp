// Differential test: FUN_00593d40 (0x00593D40, __thiscall(a1), RET 4) against the original code. Direct callees mocked (arity from their own RET n): 0x00597ED0 (ECX = element, ONE stack argument, RET 4;
// sites 0x00593D87, 0x00593DC7), 0x00596CB0 (plain RET; site 0x00593D8E) and 0x00596A40 (plain RET; site 0x00593DCE). The wheel counts [this+0x88] / [this+0x8C] are driven through
// -2, -1, 0, 1, 2, 3, 4 (signed `jle` / `jl`, zero and negative skip the loop), a1 is random; the three float constants are written to this+0x90/94/98 (post-state compared). EAX = the last read
// of [this+0x8C], compared in full. The record array block is 0x1400 bytes (the callees are mocked: they only log ECX and the argument).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00593d40.cpp"

LAB_TEST(0x00593D40, 174, FUN_00593d40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00593D40;
    lab::CallMocks cm;
    cm.mock(0x00597ED0, (void*)&lab::MockU32<0x00597ED0, uint32_t>::fn);
    cm.mock(0x00596CB0, (void*)&lab::MockU32<0x00596CB0>::fn);
    cm.mock(0x00596A40, (void*)&lab::MockU32<0x00596A40>::fn);
    cm.sites({0x00593D87, 0x00593D8E, 0x00593DC7, 0x00593DCE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 0x88, (uint32_t)((int32_t)c.rng.below(7) - 2));
        lab::put32(self, 0x8C, (uint32_t)((int32_t)c.rng.below(7) - 2));
        if (c.rng.below(16) == 0) lab::put32(self, 0x8C, 0x80000000u);              // most negative: still `jle`
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00593d40(self, nullptr, a1); });
    }
}
