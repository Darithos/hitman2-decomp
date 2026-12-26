// Differential test: ZGeomParticle_Load (0x004B3830, __thiscall, one argument, RET 4) against the original code. Every callee is a __thiscall with one stack
// argument (a field address) and RET 4 (read from their asm): the four ZLoadGame operator>> helpers and ZParamParticle::Load 0x005CA430. Each mock logs ECX and
// the address and writes a random dword through it (so a wrong address shows in the post-state; vector/matrix helpers: their first dword), and returns a random
// value; the last one's EAX comes back with AL = 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZGeomParticle_Load.cpp"

namespace {
template <unsigned SLOT> struct GplWrite {
    static uint32_t __fastcall fn(void* self, void*, uint8_t* p) {
        lab::rec(SLOT, self, p);
        const uint32_t v = lab::ret32();
        if (SLOT == 0x0042BE20) *p = (uint8_t)v; else memcpy(p, &v, 4);
        return lab::ret32();
    }
};
}

LAB_TEST(0x004B3830, 397, ZGeomParticle_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B3830;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&GplWrite<0x0042BDE0>::fn);
    cm.mock(0x0042BE20, (void*)&GplWrite<0x0042BE20>::fn);
    cm.mock(0x0042BEA0, (void*)&GplWrite<0x0042BEA0>::fn);
    cm.mock(0x0042BEE0, (void*)&GplWrite<0x0042BEE0>::fn);
    cm.mock(0x005CA430, (void*)&lab::MockU32<0x005CA430, uint32_t>::fn);
    cm.sites({0x004B384A, 0x004B3858, 0x004B3866, 0x004B3874, 0x004B3882, 0x004B3890, 0x004B389E, 0x004B38AC, 0x004B38BA, 0x004B38C8, 0x004B38D6,
              0x004B38E4, 0x004B38F2, 0x004B3900, 0x004B390E, 0x004B391C, 0x004B392A, 0x004B3938, 0x004B3946, 0x004B3954, 0x004B3962, 0x004B3970,
              0x004B397E, 0x004B398C, 0x004B399A, 0x004B39A8, 0x004B39B1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZGeomParticle_Load(self, nullptr, stream); });
    }
}
