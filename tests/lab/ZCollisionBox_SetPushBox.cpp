// Differential test: ZCollisionBox::SetPushBox (0x0060EC20), __thiscall RET 0xC (a1, a2, a3): byte this+0x98 = 1, [this+0x8C..0x94] = the 3 dwords at a3, 0x006126B0(this, this+0x80, a2)
// (__thiscall RET 8, mocked at site 0x0060EC57), then 0x006128A0 three times (__thiscall RET 8, x87, NEVER writes EAX, mocked at sites 0x0060EC6A / 0x0060EC79 / 0x0060EC85 with a NAKED
// pass-through that logs ECX, the entry EAX and both arguments and returns the entry EAX unchanged 2/3 of the time, else a random value). EAX = the last call's result in full: the original
// enters the three calls with EAX = a1+0x18, this+0x68, and the previous call's result; a missing preload fails the test. a1 / a3 are random blocks; a2 is a random 32-bit pointer value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCollisionBox_SetPushBox.cpp"

namespace {
uint32_t __cdecl spb_H(uint32_t eaxIn, void* ecxIn, uint32_t outp, uint32_t inp) {
    lab::rec(0x006128A0, ecxIn, eaxIn, outp, inp);
    const uint32_t r = lab::ret32();
    return (r % 3 != 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void spb_M() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push ecx
                                       push eax
                                       call spb_H
                                       add  esp, 16
                                       ret  8 } }
} // namespace

LAB_TEST(0x0060EC20, 111, ZCollisionBox_SetPushBox) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, const void*, const void*);
    const Fn original = (Fn)0x0060EC20;
    lab::CallMocks cm;
    cm.mock(0x006126B0, (void*)&lab::MockU32<0x006126B0, void*, void*>::fn);
    cm.mock(0x006128A0, (void*)&spb_M);
    cm.sites({0x0060EC57, 0x0060EC6A, 0x0060EC79, 0x0060EC85});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t b1[0x40];
    alignas(16) uint8_t b3[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(b1, sizeof b1);
    sc.add(b3, sizeof b3);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b3, sizeof b3);
        const void* const a2 = (const void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, b1, a2, b3); }, [&] { return h2::impl::ZCollisionBox_SetPushBox(self, nullptr, b1, a2, b3); });
    }
}
