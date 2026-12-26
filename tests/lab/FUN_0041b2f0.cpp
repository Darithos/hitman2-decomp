// Differential test: FUN_0041b2f0 (0x0041B2F0) against the original code: `mov ecx,[ecx+0x31]; jmp 0x005F2C00` (tail jump to `xor eax,eax; ret`; E9 site 0x0041B2F3).
//   0x005F2C00 is mocked at the jump site with the __thiscall mock MockU32 (logs ECX = the unaligned dword at this+0x31, scripted random full EAX; the real stub returns 0 and ignores
//   ECX, a random result proves the result of the callee is what is returned).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b2f0.cpp"

LAB_TEST(0x0041B2F0, 8, FUN_0041b2f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041B2F0;
    lab::CallMocks cm;
    cm.mock(0x005F2C00, (void*)&lab::MockU32<0x005F2C00>::fn);
    cm.sites({0x0041B2F3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041b2f0(self, nullptr); });
    }
}
