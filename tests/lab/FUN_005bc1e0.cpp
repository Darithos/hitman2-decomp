// Differential test: FUN_005bc1e0 (0x005BC1E0): flag byte != 0 -> 0x005BBFA0(this, 0x2000, 0), else 0x005BBFA0(this, 0, 0x2000); EAX = the callee's result. The callee (__thiscall, two stack
// arguments, RET 8; call sites 0x005BC1EF and 0x005BC1FE) is mocked and logs ECX and both arguments. The argument has random upper bytes (only the low byte is tested: 0x100 must count as zero).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005bc1e0.cpp"

LAB_TEST(0x005BC1E0, 38, FUN_005bc1e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005BC1E0;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x005BC1EF, 0x005BC1FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flag = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: flag &= 0xFFFFFF00u; break;          // byte zero, junk above
            case 1: flag = 0; break;
            case 2: flag = (flag & 0xFFFFFF00u) | 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::FUN_005bc1e0(self, nullptr, flag); });
    }
}
