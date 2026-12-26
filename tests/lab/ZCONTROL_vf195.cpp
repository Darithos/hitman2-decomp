// Differential test: ZCONTROL_vf195 (0x004BFC60) against the original code. The FULL EAX is compared on both paths.
//   message != 0x104 : the original ends `xor al,al`, so EAX = (caller's EAX on entry & 0xFFFFFF00): the original is called through lab::EaxThunk with a random entry EAX K and the
//                      reimplementation gets the same K as `entryEax`.
//   message == 0x104 : `mov eax,[ecx] ; call [eax+0x2E8] ; mov al,1` -> (vf186's EAX & 0xFFFFFF00) | 1. Slot 186 (RET 0) is a naked EAX pass-through mock: like the real methods it sometimes
//                      returns WITHOUT writing EAX (the vtable pointer the original loaded into EAX comes back), sometimes writes only AL, sometimes a full EAX. Only right when the
//                      reimplementation preloads EAX = [this] (naked thunk ZCONTROL_vf195_CallThisEax0).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf195.cpp"

namespace {
uint32_t __cdecl H186(void* self, uint32_t eaxIn) {
    lab::rec(186, self);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M186() {             // __thiscall, no stack arguments, RET 0: calls H186(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H186
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BFC60, 28, ZCONTROL_vf195) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BFC60);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(186, (void*)&M186);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t m = (c.rng.below(2) == 0) ? 0x104u : (c.rng.below(2) == 0) ? 0x103u + c.rng.below(3) : c.rng.u32();
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, m); }, [&] { return h2::impl::ZCONTROL_vf195(self, k, m); });
    }
}
