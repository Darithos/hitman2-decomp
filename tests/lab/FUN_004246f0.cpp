// Differential test: FUN_004246f0 (0x004246F0) against the original code: `mov ecx,0x6A8330 ; jmp 0x00424720` (no arguments, plain RET). The jump target 0x00424720 (__thiscall, no stack argument,
// full EAX) is mocked at the jmp site (0x004246F5): it logs ECX (= 0x006A8330, the address of the global object) and returns a random EAX. The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004246f0.cpp"

LAB_TEST(0x004246F0, 10, FUN_004246f0) {
    typedef uint32_t(__thiscall * Fn)();
    const Fn original = (Fn)0x004246F0;
    lab::CallMocks cm;
    cm.mock(0x00424720, (void*)&lab::MockU32<0x00424720>::fn);
    cm.sites({0x004246F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_004246f0(nullptr, nullptr); });
    }
}
