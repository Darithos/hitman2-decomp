// Differential test: FUN_00579410 (0x00579410, scalar deleting destructor, RET 4) against the original code. Lab v2: the destructor body 0x00579430 (__thiscall, no stack args, plain RET, SEH
// frame and eight frees in the real one; here a mock, it never writes EAX in the contract: the junk the mock leaves must not reach the caller) and the free 0x004029D0 (__cdecl, one stack arg
// popped by the caller) are mocked; the order of the two calls is part of the call log. EAX (this) is compared in full for two different `this` objects.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00579410.cpp"

namespace {
uint32_t __cdecl F9410_DeleteMock(void* p) {          // plain RET: the original does `add esp, 4` itself
    lab::rec(0x004029D0, nullptr, p);
    return lab::ret32();
}
}

LAB_TEST(0x00579410, 30, FUN_00579410) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // RET 4; EAX = this
    const Fn original = (Fn)0x00579410;
    lab::CallMocks cm;
    cm.mock(0x00579430, (void*)&lab::MockU32<0x00579430>::fn);
    cm.mock(0x004029D0, (void*)&F9410_DeleteMock);
    cm.sites({0x00579413, 0x00579420});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t flags = c.rng.u32();                                  // only bit 0 of the low byte decides
        switch (i & 7) {
            case 0: flags = 0; break;
            case 1: flags = 1; break;
            case 2: flags = 0xFFFFFFFEu; break;
            case 3: flags = 0xFFFFFFFFu; break;
            case 4: flags = 0x00000100u; break;                        // bit 8 set only: a byte test must NOT see it
            case 5: flags = 0x00000101u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::FUN_00579410(self, nullptr, flags); });
    }
}
