// Differential test: ZMovementBase__Move (0x0052B100, `jmp 0x00458350`) against the original code (tail call, E9 site 0x0052B100). The target (ZMovementBaseMove::Move: __thiscall, five stack
// arguments, RET 0x14: read from its asm) is mocked at the jmp site; the mock logs ECX and the five arguments and pops 0x14. Its scripted result is the result of the thunk (full EAX
// compared); the stack must be balanced (the target's RET 0x14 returns to the caller).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZMovementBase__Move.cpp"

LAB_TEST(0x0052B100, 5, ZMovementBase__Move) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052B100;
    lab::CallMocks cm;
    cm.mock(0x00458350, (void*)&lab::MockU32<0x00458350, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0052B100});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZMovementBase__Move(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
