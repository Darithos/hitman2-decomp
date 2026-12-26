// Differential test: FUN_0057b6d0 (0x0057B6D0, __thiscall + one unread stack argument, RET 4). Packed object: flag byte [+0x76], toggle byte [+0x78], pointer [+0x7D] (odd offset), dword [+0x9F], word [+0xA7].
//  * flag == 0: nothing happens, EAX = (entry EAX & 0xFFFFFF00): the original is entered through lab::EaxThunk with a random EAX, ours gets it as `entryEax`;
//  * flag != 0: slot 72 (0x120) of the receiver's vtable is a NAKED mock (pops 12 bytes = three arguments) that logs ECX, its ENTRY EAX (the vtable pointer), EDX (= the first argument), the three
//    arguments, and returns the entry EAX unchanged / with only AL replaced / random: the full EAX proves the preload and the `setz al` merge; the toggle byte is compared in the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0057b6d0.cpp"

namespace {
uint32_t __cdecl B6_H(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(72, ecxv, a1, a2, a3, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void B6_Mock72() {                                 // __thiscall, three stack arguments, RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push edx
        push eax
        push ecx
        call B6_H
        add  esp, 24
        ret  12
    }
}
}

LAB_TEST(0x0057B6D0, 55, FUN_0057b6d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0057B6D0);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(72, (void*)&B6_Mock72);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::putp(obj[0], 0, vt.slot);
        lab::putp(obj[1], 0, vt.slot);
        lab::putp(self, 0x7D, obj[c.rng.u32() & 1]);
        switch (c.rng.below(4)) {
            case 0: self[0x76] = 0; break;
            case 1: self[0x76] = 1; break;
            case 2: self[0x76] = (uint8_t)(c.rng.u32() | 0x80); break;      // non-zero with the top bit
            default: break;                                                // random (zero with probability 1/256)
        }
        switch (c.rng.below(3)) {
            case 0: self[0x78] = 0; break;
            case 1: self[0x78] = 1; break;
            default: break;
        }
        const uint32_t a = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0057b6d0(self, k, a); });
    }
}
