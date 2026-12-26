// Differential test: ZConditionList_vf127 (0x0046B2E0) against the original code. Lab v2: both direct calls are mocked:
//   0x0046B300  __thiscall, no stack args (the ZConditionList destructor body)        0x0043EE40  __cdecl, one stack arg, the caller pops it (the free)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZConditionList_vf127.cpp"

namespace {
uint32_t __cdecl ZConditionList_vf127_FreeMock(uint32_t p) {           // plain RET: the original does `add esp, 4` itself
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x0046B2E0, 30, ZConditionList_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4; EAX = this
    const Fn original = (Fn)0x0046B2E0;
    lab::CallMocks cm;
    cm.mock(0x0046B300, (void*)&lab::MockU32<0x0046B300>::fn);         // __thiscall, no stack args; result ignored by the caller (random junk in EAX)
    cm.mock(0x0043EE40, (void*)&ZConditionList_vf127_FreeMock);
    cm.sites({0x0046B2E3, 0x0046B2F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];                                  // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();                                  // only bit 0 decides; vary the other bits and the other bytes too
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;                        // bit 0 clear, everything else set
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                        // bit 8 set only: a byte test must NOT see it
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); },
                  [&] { return h2::impl::ZConditionList_vf127(self, nullptr, flags); });
    }
}
