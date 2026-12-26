// Differential test: FUN_005f7330 (0x005F7330, __thiscall, one stack argument a1, RET 4). `entryEax` function: with a1 + 0xB4 == 0 (a1 = 0xFFFFFF4C) nothing runs and the original returns
// the caller's EAX (called through lab::EaxThunk, same K as entryEax). Otherwise the sub-object at a1+0xB4 (its vtable at that address) has slots 18 (`call [vtbl+0x48]`, out pointer) and 20
// (`call [vtbl+0x50]`, out pointer; its entry EAX is &local the first time and the vtable pointer afterwards) as NAKED mocks that write the 12-byte local (dword 0 = 0 or non-zero: the loop
// ends or goes on). The entry EAX is logged except when it is the local's own stack address (which differs between the two runs: it is logged as a token and a fixed random value returned
// instead). `this` has slot 11 (MockVoid: a1 and the pushed vf20 result are logged). Full EAX of the last vf20 call compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f7330.cpp"

namespace {
uint32_t __cdecl N5f7330_H18(uint32_t eaxIn, void* ecxIn, uint32_t* out) {
    lab::rec(18, ecxIn, eaxIn);
    for (int k = 0; k < 3; ++k) out[k] = lab::ret32();
    if (lab::ret32() % 3 == 0) out[0] = 0;
    else out[0] |= 1u;
    return lab::ret32();
}
__declspec(naked) void N5f7330_M18() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call N5f7330_H18
                                               add  esp, 12
                                               ret  4 } }
uint32_t __cdecl N5f7330_H20(uint32_t eaxIn, void* ecxIn, uint32_t* out) {
    const bool isOut = (eaxIn == (uint32_t)(uintptr_t)out);
    lab::rec(20, ecxIn, isOut ? 0xA11CE000u : eaxIn);
    for (int k = 0; k < 3; ++k) out[k] = lab::ret32();
    if (lab::ret32() % 2 == 0) out[0] = 0;
    else out[0] |= 1u;
    if (isOut) return lab::ret32();                                  // never hand a stack address on to the log
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void N5f7330_M20() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call N5f7330_H20
                                               add  esp, 12
                                               ret  4 } }
} // namespace

LAB_TEST(0x005F7330, 92, FUN_005f7330) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F7330);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf, vtSub;
    vtSelf.set(11, (void*)&lab::MockVoid<11, uint32_t, uint32_t>::fn);
    vtSub.set(18, (void*)&N5f7330_M18);
    vtSub.set(20, (void*)&N5f7330_M20);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(arg, 0xB4, vtSub.slot);
        const bool nul = c.rng.below(8) == 0;
        const uint32_t a1 = nul ? 0xFFFFFF4Cu : (uint32_t)(uintptr_t)arg;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f7330(self, k, a1); });
    }
}
