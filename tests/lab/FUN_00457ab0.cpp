// Differential test: FUN_00457ab0 (0x00457AB0) against the original code (__thiscall, 3 stack arguments, RET 12 through the tail jump).
// The tail-jump target 0x00457900 (__thiscall, RET 12, reads ECX first) is mocked at the jmp site 0x00457ACF with a __fastcall mock that logs
// ECX and the three dwords it pops and returns a random full EAX (the function's result). The count [this+0x74] is driven below, equal to and above
// index+1 (unsigned), and index = 0xFFFFFFFF (index+1 wraps to 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00457ab0.cpp"

LAB_TEST(0x00457AB0, 36, FUN_00457ab0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00457AB0;
    lab::CallMocks cm;
    cm.mock(0x00457900, (void*)&lab::MockU32<0x00457900, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00457ACF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), f = c.rng.u32();
        uint32_t index = c.rng.coin() ? c.rng.below(0x100) : c.rng.u32();
        if (c.rng.below(8) == 0) index = 0xFFFFFFFFu;
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 0x74, index + 1u); break;          // equal: no store
            case 1: lab::put32(self, 0x74, index); break;               // one below: store
            case 2: lab::put32(self, 0x74, index + 2u); break;          // one above: no store
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, index, f); }, [&] { return h2::impl::FUN_00457ab0(self, nullptr, a, index, f); });
    }
}
