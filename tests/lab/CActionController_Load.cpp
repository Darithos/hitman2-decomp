// Differential test: CActionController_Load (0x00488D40, __thiscall, one argument, RET 4) against the original code. 0x004885D0 (__thiscall, ECX = this+0x76, one stack argument,
// RET 4) is mocked: it logs ECX and the argument; its random result must NOT reach EAX (the original returns 1 in full). The global 0x006ABE7C is declared (the original clears it).
// The flags dword at this+8 and the dword at this+0x72 are random inputs; the post-state compare sees the bit-6 clear and both stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CActionController_Load.cpp"

LAB_TEST(0x00488D40, 41, CActionController_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00488D40;
    lab::CallMocks cm;
    cm.mock(0x004885D0, (void*)&lab::MockU32<0x004885D0, uint32_t>::fn);
    cm.sites({0x00488D54});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006ABE7C, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (i % 7 == 0) lab::put32(self, 8, 0xFFFFFFFFu);
        if (i % 11 == 0) lab::put32(self, 8, 0x00000040u);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CActionController_Load(self, nullptr, stream); });
    }
}
