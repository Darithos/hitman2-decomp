// Differential test: FUN_005e4100 (0x005E4100, __thiscall, no stack argument, plain RET): p = [this+0xC], size = [this+0x14] - p; if (p == 0 || size == 0) EAX = size, else EAX = 0x005C93B0(p, size)
// (a RET 8 callee mocked at its call site; logs ECX = this+0xC, p and size). The three paths are all driven: p == 0 (EAX = [this+0x14]), size == 0 (EAX = 0) and the call. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e4100.cpp"

LAB_TEST(0x005E4100, 27, FUN_005e4100) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005E4100;
    lab::CallMocks cm;
    cm.mock(0x005C93B0, (void*)&lab::MockU32<0x005C93B0, uint32_t, uint32_t>::fn);
    cm.sites({0x005E4115});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0xC, 0); break;                                         // p == 0: EAX = [this+0x14]
            case 1: lab::put32(self, 0x14, lab::get32(self, 0xC)); break;                    // size == 0
            case 2: lab::put32(self, 0xC, 0); lab::put32(self, 0x14, 0); break;             // both zero
            default: break;                                                                  // the call (random p, size)
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e4100(self, nullptr); });
    }
}
