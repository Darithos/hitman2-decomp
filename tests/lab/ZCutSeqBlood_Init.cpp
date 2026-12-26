// Differential test: ZCutSeqBlood::Init (0x00497200) against the original code. this+0x6E -> object (vtable with a NAKED mock in slot 48: one stack argument, sometimes returns
// WITHOUT writing EAX, sometimes only AL, sometimes all of EAX; entry EAX logged), object+8 -> flag block whose dword +0x3C has bit 10 set / clear (both paths).
// EAX = the slot's result when called, else the loaded pointer object[+8].
#include "lab.h"
#include "../../src/engine/ZCutSeqBlood_Init.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl H48(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(48, self, a, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M48() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H48
                                       add  esp, 12
                                       ret  4 } }
} // namespace

LAB_TEST(0x00497200, 32, ZCutSeqBlood_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00497200;
    lab::MockVT vt;
    vt.set(48, (void*)&M48);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t flg[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(flg, sizeof flg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, flg, sizeof flg);
        lab::putp(self, 0x6E, obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(obj, 8, flg);
        uint32_t f = lab::get32(flg, 0x3C);
        switch (c.rng.below(3)) {
            case 0: f |= 0x400u; break;                // bit 10 set: no call
            case 1: f &= ~0x400u; break;               // bit 10 clear: call
            default: f ^= 0x400u << c.rng.below(2); break;
        }
        lab::put32(flg, 0x3C, f);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZCutSeqBlood_Init(self, nullptr, a, b); });
    }
}
