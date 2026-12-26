// Differential test: FUN_00455150 (0x00455150) against the original code: `mov [ecx],0x00646078 ; jmp 0x0043BB50`. The jump target is mocked at the jmp site (0x00455156) by a
// __thiscall mock (no stack argument, plain RET) that logs ECX and returns a random full EAX; the stored vtable dword, the log (ECX = this) and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00455150.cpp"

LAB_TEST(0x00455150, 11, FUN_00455150) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00455150;
    lab::CallMocks cm;
    cm.mock(0x0043BB50, (void*)&lab::MockU32<0x0043BB50>::fn);
    cm.sites({0x00455156});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[2][0x20];
    lab::Scene sc;
    sc.add(blk[0], sizeof blk[0]);
    sc.add(blk[1], sizeof blk[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk[0], sizeof blk[0]);
        lab::fill(c.rng, blk[1], sizeof blk[1]);
        void* const self = blk[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00455150(self, nullptr); });
    }
}
