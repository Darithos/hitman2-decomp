// Differential test: FUN_00591da0 (0x00591DA0, thiscall, plain RET): r = 0x00591DD0(this, this+4) (mocked __thiscall, one stack argument, RET 4; the logged ECX and argument prove the receiver
// and `lea eax,[esi+4]`), then [this+0xC] -= 1 (read after the call), EAX = r in full (the callee writes all of EAX: its first instruction is `mov eax,[esp+4]`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00591da0.cpp"

LAB_TEST(0x00591DA0, 17, FUN_00591da0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00591DA0;
    lab::CallMocks cm;
    cm.mock(0x00591DD0, (void*)&lab::MockU32<0x00591DD0, uint32_t>::fn);
    cm.sites({0x00591DA7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        if ((i & 3) == 0) lab::put32(self, 0xC, 0);              // decrement wraps
        if ((i & 3) == 1) lab::put32(self, 0xC, 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00591da0(self, nullptr); });
    }
}
