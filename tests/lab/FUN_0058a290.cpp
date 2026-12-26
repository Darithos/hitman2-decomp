// Differential test: FUN_0058a290 (0x0058A290, scalar deleting destructor of a tracklink interface class) against the original code. Lab v2: the base destructor body 0x00567410
// (__thiscall, no stack args, plain RET) and the free 0x004029D0 (__cdecl, one stack arg popped by the caller) are mocked; the order of the two calls is part of the call log.
// EAX (this) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0058a290.cpp"

namespace {
uint32_t __cdecl DelMock_58a290(void* p) {          // plain RET: the original does `add esp, 4` itself
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x0058A290, 30, FUN_0058a290) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4; EAX = this
    const Fn original = (Fn)0x0058A290;
    lab::CallMocks cm;
    cm.mock(0x00567410, (void*)&lab::MockU32<0x00567410>::fn);        // __thiscall, no stack args; the junk it leaves in EAX must not reach the caller
    cm.mock(0x004029D0, (void*)&DelMock_58a290);
    cm.sites({0x0058A293, 0x0058A2A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                  // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();                                  // only bit 0 of the low byte decides; vary the rest too
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;                        // bit 0 clear, everything else set
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                        // bit 8 set only: a byte test must NOT see it
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::FUN_0058a290(self, nullptr, flags); });
    }
}
