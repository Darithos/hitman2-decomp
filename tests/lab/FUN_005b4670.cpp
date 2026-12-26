// Differential test: FUN_005b4670 (0x005B4670, `add ecx,4; jmp 0x005B4400`) against the original code. The jump target is mocked at the jmp site (0x005B4673): __thiscall, one stack
// argument (RET 4, read from its asm), logs ECX (= this+4) and the argument and returns a random EAX. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b4670.cpp"

LAB_TEST(0x005B4670, 8, FUN_005b4670) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B4670;
    lab::CallMocks cm;
    cm.mock(0x005B4400, (void*)&lab::MockU32<0x005B4400, uint32_t>::fn);          // __thiscall, one stack argument
    cm.sites({0x005B4673});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005b4670(self, nullptr, a); });
    }
}
