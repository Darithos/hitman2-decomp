// Differential test: ZHM2StickCam_Save (0x004F5330) against the original code. 0x004EAB30 (__thiscall, one stack argument, RET 4) and 0x0042BDC0 (operator<<, __thiscall, one stack argument,
// RET 4; the real one writes all of EAX) are mocked (ECX and argument logged, random full-EAX results). The three unaligned dwords at this+0x1A1/0x1A5/0x1A9 are random, so the argument
// of each 0x0042BDC0 call is checked. EAX = (result of the third call & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2StickCam_Save.cpp"

LAB_TEST(0x004F5330, 63, ZHM2StickCam_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F5330;
    lab::CallMocks cm;
    cm.mock(0x004EAB30, (void*)&lab::MockU32<0x004EAB30, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004F5339, 0x004F5347, 0x004F5355, 0x004F5363});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    alignas(16) uint8_t ar[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::ZHM2StickCam_Save(self, nullptr, ar); });
    }
}
