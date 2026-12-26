// Differential test: ZLightOverlay_InitSprites (0x0047AF80, __thiscall, no argument, plain RET) against the original code. Both callees are mocked: 0x0047AFB0 (__thiscall, no stack
// argument; logs ECX) and 0x0047B030 (__thiscall, ONE stack argument = the address of flare i, RET 4; logs ECX and the pointer, returns a random full EAX). The six results land in
// this+0x70.. (post-state) and the last one is EAX (compared in full). Callee-saved registers are checked by lab::Mine.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_InitSprites.cpp"

LAB_TEST(0x0047AF80, 46, ZLightOverlay_InitSprites) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0047AF80;
    lab::CallMocks cm;
    cm.mock(0x0047AFB0, (void*)&lab::MockU32<0x0047AFB0>::fn);
    cm.mock(0x0047B030, (void*)&lab::MockU32<0x0047B030, const void*>::fn);
    cm.sites({0x0047AF86, 0x0047AF99});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLightOverlay_InitSprites(self, nullptr); });
    }
}
