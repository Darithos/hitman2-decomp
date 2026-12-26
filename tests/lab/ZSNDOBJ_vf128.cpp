// Differential test: ZSNDOBJ_vf128 (0x004549B0), RET 8: `mov ecx,[ecx+8]; mov [esp+8],0x38003; mov [esp+4],0; jmp 0x005BBFA0` (tail call, E9 site 0x004549C3).
//   0x005BBFA0  __thiscall(ECX = [this+8], a1 = 0, a2 = 0x38003), RET 8; it writes EAX on every path: MockU32 with two arguments (random full EAX).
//   The two stack arguments given to the function are random and must be ignored (and popped: a wrong count unbalances the stack and fails).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_vf128.cpp"

LAB_TEST(0x004549B0, 24, ZSNDOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004549B0;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x004549C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t x = c.rng.u32(), y = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x, y); }, [&] { return h2::impl::ZSNDOBJ_vf128(self, nullptr, x, y); });
    }
}
