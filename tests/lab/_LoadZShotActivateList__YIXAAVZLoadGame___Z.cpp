// Differential test: _LoadZShotActivateList__YIXAAVZLoadGame___Z (0x0041C280, LoadZShotActivateList(ZLoadGame&), __fastcall) against the original code.
// Lab v2: virtual slot 6 is mocked (vtable) and the two direct calls of 0x0042BDE0 (operator>>, __thiscall, RET 4) are mocked; the result of the LAST call
// (the second operator>>) is what the original leaves in EAX, so that mock returns a scripted random value and the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/_LoadZShotActivateList__YIXAAVZLoadGame___Z.cpp"

LAB_TEST(0x0041C280, 41, _LoadZShotActivateList__YIXAAVZLoadGame___Z) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x0041C280;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);                       // load.vf6(dst, 0x20): result overwritten by the next call
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);              // __thiscall, 1 stack arg, returns EAX
    cm.sites({0x0041C296, 0x0041C2A2});                                               // the two `call 0x0042bde0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::_LoadZShotActivateList__YIXAAVZLoadGame___Z(self, nullptr); });
    }
}
