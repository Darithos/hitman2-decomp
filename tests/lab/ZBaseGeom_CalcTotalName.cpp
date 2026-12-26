// Differential test: ZBaseGeom_CalcTotalName (0x005BDE90, __thiscall, two stack arguments, RET 8, EAX = the first argument): with an owner object at [this+0x54] it calls the owner's slot 113 (0x1C4;
// two stack arguments: pName, arg; the real target 0x0043C550 is RET 8; MockU32 in a MockVT, ECX = the owner); without one it calls 0x005B2980 (__thiscall, ECX = pName, one stack argument = the
// .rdata literal 0x00684A94, RET 4; mocked at its call site). The owner pointer is null about a third of the time. EAX (= pName on both paths) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBaseGeom_CalcTotalName.cpp"

LAB_TEST(0x005BDE90, 61, ZBaseGeom_CalcTotalName) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005BDE90;
    lab::CallMocks cm;
    cm.mock(0x005B2980, (void*)&lab::MockU32<0x005B2980, uint32_t>::fn);
    cm.sites({0x005BDEC1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(113, (void*)&lab::MockU32<113, void*, uint32_t>::fn);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t owner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::putp(owner, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x54, 0);
        else lab::putp(self, 0x54, owner);
        void* const pName = (void*)(uintptr_t)c.rng.u32();
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pName, arg); }, [&] { return h2::impl::ZBaseGeom_CalcTotalName(self, nullptr, pName, arg); });
    }
}
