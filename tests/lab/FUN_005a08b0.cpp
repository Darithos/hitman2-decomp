// Differential test: FUN_005a08b0 (0x005A08B0) against the original code. __thiscall, 1 stack argument (RET 4); EAX = this. Two direct calls are mocked, both __thiscall with
// 1 stack argument (RET 4): 0x00598BC0 (site 0x005A08B9, ECX = this) and 0x005A08F0 (site 0x005A08C2, ECX = this+0x51). Then the class name string at 0x006966E8
// ("CFindPath3Context_packed", 25 bytes with the NUL) is copied to this+0 byte by byte (read through the address of the .data string, not declared as a global).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005a08b0.cpp"

LAB_TEST(0x005A08B0, 49, FUN_005a08b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005A08B0;
    lab::CallMocks cm;
    cm.mock(0x00598BC0, (void*)&lab::MockU32<0x00598BC0, uint32_t>::fn);
    cm.mock(0x005A08F0, (void*)&lab::MockU32<0x005A08F0, uint32_t>::fn);
    cm.sites({0x005A08B9, 0x005A08C2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005a08b0(self, nullptr, a); });
    }
}
