// Differential test: ZOnScreenDisplay_SetAmmoType (0x00563400, __thiscall, three stack arguments, RET 12) against the original code. The two pointer fields of the 0x2C-byte records
// (this+0x1D9+i*0x2C, this+0x205+i*0x2C) point at small target blocks, or (one time in eight) at this+0x611 itself so the original's re-read of [this+0x611] after the first store is
// exercised. kind covers -3..16 (every jump table index, the default below 1 and above 12), the flag byte is zero a third of the time. 0x00563540 / 0x005639E0 (thiscall, 1 arg,
// RET 4) are naked pass-throughs returning their entry EAX (kind-1 / the previous result: deterministic) / partial / random; the full EAX and every store are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZOnScreenDisplay_SetAmmoType.cpp"

namespace {
alignas(16) uint8_t T563400_tgt[4][0x10];
uint32_t __cdecl T563400_H(uint32_t slot, uint32_t eaxIn, void* ecxv, uint32_t a) {
    lab::rec(slot, ecxv, a);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T563400_M563540() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0x563540
        call T563400_H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void T563400_M5639E0() {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 0x5639E0
        call T563400_H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x00563400, 269, ZOnScreenDisplay_SetAmmoType) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00563400;
    lab::CallMocks cm;
    cm.mock(0x00563540, (void*)&T563400_M563540);
    cm.mock(0x005639E0, (void*)&T563400_M5639E0);
    cm.sites({0x005634F4, 0x005634FC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x640];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& t : T563400_tgt) sc.add(t, sizeof t);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& t : T563400_tgt) lab::fill(c.rng, t, sizeof t);
        for (int k = 0; k <= 0x18; ++k)
            lab::putp(self, 0x1D9 + k * 0x2C, c.rng.below(8) == 0 ? (void*)(self + 0x611) : (void*)T563400_tgt[c.rng.below(4)]);
        lab::put32(self, 0x611, (uint32_t)((int)c.rng.below(0x1B) - 5));
        const uint32_t kind = (uint32_t)((int)c.rng.below(20) - 3);
        const uint32_t flag = (c.rng.below(3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();
        const uint32_t count = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, kind, flag, count); }, [&] { return h2::impl::ZOnScreenDisplay_SetAmmoType(self, nullptr, kind, flag, count); });
    }
}
