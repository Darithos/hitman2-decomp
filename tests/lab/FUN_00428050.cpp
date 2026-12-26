// Differential test: FUN_00428050 (0x00428050, __thiscall, 2 stack args, RET 8, global 0x006A8C58 = object pointer, rep stosd/stosb) against the original. size 0..0x70 (zero, multiples of 16, not
// multiples), buf null (allocation path: 0x004285F0 RET 8, 0x004285D0 RET 4 -> a zero-filled-by-the-function buffer, slot 18 with 3 args) or a caller buffer. Buffers are 0x100 bytes of random
// bytes in the Scene: the zeroed span and the untouched rest are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428050.cpp"

LAB_TEST(0x00428050, 127, FUN_00428050) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428050;
    lab::MockVT vt;
    vt.set(18, (void*)&lab::MockU32<18, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t zbuf[0x100];
    alignas(16) uint8_t cbuf[0x100];
    alignas(16) uint8_t alloc[0x20];
    lab::g_retPtrs = {zbuf};
    lab::CallMocks cm;
    cm.mock(0x004285F0, (void*)&lab::MockU32<0x004285F0, uint32_t, uint32_t>::fn);
    cm.mock(0x004285D0, (void*)&lab::MockPtr<0x004285D0, uint32_t>::fn);
    cm.sites({0x00428072, 0x0042808A, 0x0042809D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(zbuf, sizeof zbuf);
    sc.add(cbuf, sizeof cbuf);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, zbuf, sizeof zbuf);
        lab::fill(c.rng, cbuf, sizeof cbuf);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        uint32_t size;
        switch (c.rng.below(5)) {
            case 0: size = 0; break;
            case 1: size = 16 * c.rng.below(8); break;
            default: size = c.rng.below(0x71); break;
        }
        const uint32_t buf = c.rng.below(3) == 0 ? (uint32_t)(uintptr_t)cbuf : 0u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, size, buf); }, [&] { return h2::impl::FUN_00428050(self, nullptr, size, buf); });
    }
}
