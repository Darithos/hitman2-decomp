// Differential test: ZHM2Camera1stp_Init (0x004EC160) against the original code. __thiscall(this, a, b), RET 8, EAX = 0. Direct calls mocked: 0x004ECE60 (no stack arg, mocked at 0x004EC164),
// 0x004E9F00 (RET 8, 0x004EC175), 0x005C1430 (ECX = b, no stack arg, 0x004EC191), 0x00424330 (1 stack arg, ECX = [g_pSysInterface+0x98], 0x004EC1A2). Global g_pSysInterface 0x006A8C64 is a pointer
// fixture (lab::SysIf). b points at a pointer that points at a byte block: the byte (& 0x3F) == 8 path is driven with 0x08, 0x48, 0x88, 0xC8 and random bytes.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2Camera1stp_Init.cpp"

LAB_TEST(0x004EC160, 141, ZHM2Camera1stp_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004EC160;
    lab::CallMocks cm;
    cm.mock(0x004ECE60, (void*)&lab::MockU32<0x004ECE60>::fn);
    cm.mock(0x004E9F00, (void*)&lab::MockU32<0x004E9F00, uint32_t, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x004EC164, 0x004EC175, 0x004EC191, 0x004EC1A2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t blkB[0x10];
    alignas(16) uint8_t blkC[0x10];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blkB, sizeof blkB);
    sc.add(blkC, sizeof blkC);
    sys.declare(sc);
    const uint8_t bytes[] = {0x08, 0x48, 0x88, 0xC8, 0x00, 0x3F, 0xFF, 0x07};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blkB, sizeof blkB);
        lab::fill(c.rng, blkC, sizeof blkC);
        sys.fill(c.rng);
        lab::putp(blkB, 0, blkC);
        if (i % 3 != 2) blkC[0] = bytes[c.rng.u32() % sizeof bytes];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, blkB); }, [&] { return h2::impl::ZHM2Camera1stp_Init(self, nullptr, a, blkB); });
    }
}
