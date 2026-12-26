// Differential test: ZGeomParticle_Save (0x004B3690, __thiscall, one argument, RET 4) against the original code. Every callee is a __thiscall with one stack
// argument and RET 4 (read from their asm): the four ZSaveGame operator<< helpers and ZParamParticle::Save 0x005CA3E0. Each mock logs ECX and the argument and
// returns a random value; the last one's EAX comes back with AL = 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZGeomParticle_Save.cpp"

LAB_TEST(0x004B3690, 413, ZGeomParticle_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B3690;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, uint32_t>::fn);
    cm.mock(0x0042BEC0, (void*)&lab::MockU32<0x0042BEC0, uint32_t>::fn);
    cm.mock(0x005CA3E0, (void*)&lab::MockU32<0x005CA3E0, uint32_t>::fn);
    cm.sites({0x004B36AA, 0x004B36B8, 0x004B36C6, 0x004B36D6, 0x004B36E6, 0x004B36F4, 0x004B3702, 0x004B3710, 0x004B371E, 0x004B372C, 0x004B373A,
              0x004B3748, 0x004B375A, 0x004B3768, 0x004B3776, 0x004B3784, 0x004B3794, 0x004B37A4, 0x004B37B4, 0x004B37C2, 0x004B37D2, 0x004B37E0,
              0x004B37EE, 0x004B37FC, 0x004B380A, 0x004B3818, 0x004B3821});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZGeomParticle_Save(self, nullptr, stream); });
    }
}
