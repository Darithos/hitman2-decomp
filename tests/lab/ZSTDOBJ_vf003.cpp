// Differential test: ZSTDOBJ_vf003 (0x00455160): if dword[ dword[this+0xC] + 0x23 ] != 0x200002 then dword[this+0x14] |= 0x20; tail call (E9 site 0x00455170) to 0x0043B920(this).
//   0x0043B920  __thiscall, no stack args, plain RET, starts with `mov eax,[ecx+0x14]`: MockU32 (random full EAX). The flag dword is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSTDOBJ_vf003.cpp"

LAB_TEST(0x00455160, 21, ZSTDOBJ_vf003) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00455160;
    lab::CallMocks cm;
    cm.mock(0x0043B920, (void*)&lab::MockU32<0x0043B920>::fn);
    cm.sites({0x00455170});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], typ[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(typ, sizeof typ);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, typ, sizeof typ);
        lab::putp(self, 0xC, typ);
        lab::put32(typ, 0x23, c.rng.coin() ? 0x200002u : (c.rng.coin() ? 0x200003u : c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSTDOBJ_vf003(self, nullptr); });
    }
}
