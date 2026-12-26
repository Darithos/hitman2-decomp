// Differential test: FUN_005fbd40 (0x005FBD40) against the original code. Writes the vtable pointer 0x0066228C into this and Releases the COM object at this+4 through slot 2
// (`push ecx` = the object as the ONE stack argument, RET 4, ECX = the object too) when it is non-null. The slot is a NAKED mock that sometimes returns WITHOUT writing EAX, sometimes
// writes only AL, sometimes all of EAX (it logs ECX, its argument and the EAX it was entered with: the vtable pointer). With a null sub-object the original never writes EAX: it is
// called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`), all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005fbd40.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t slot, uint32_t eaxIn, void* self, void* a) {
    lab::rec(slot, self, a, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M2() {                      // __stdcall COM Release: one stack argument (RET 4); ECX = the object
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        push 2
        call H1
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005FBD40, 20, FUN_005fbd40) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005FBD40);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(2, (void*)&M2);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, (i % 3 == 0) ? nullptr : (void*)obj);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fbd40(self, k); });
    }
}
