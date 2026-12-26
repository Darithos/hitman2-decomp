// Differential test: CCutSequenceList_FindDuplicateObject (0x00490A70, __thiscall, RET 4) against the original code. No globals, no direct calls. The list object is embedded at this+0x11C
// (its vtable pointer is the dword there): slot 18 (1 stack arg = the iterator local, which the mock logs only as `this`: the local's address differs between runs) and slot 21 (NAKED
// pass-through: returns one of 4 element blocks scripted from the seeded stream, 0, or its entry EAX (= &it, which the original then dereferences at +0xC: its return address, in both runs a
// value that never equals the key). The mock logs entry EAX - a1 (always 0 when the preload thunk is right, so a missing preload fails). EAX compared in full: element pointer or 0.
// The 1-byte alignment `nop` at 0x00490A9F is executed on the fall-through and not reproduced by the C++ (reported).
#include "lab.h"
#include "../../src/engine/CCutSequenceList_FindDuplicateObject.cpp"

namespace {
uint8_t* fdo_elems[4];
void __stdcall fdo_dummy() {}
uint32_t __fastcall fdo_M18(void* self, void*, uint32_t /*it*/) {
    lab::rec(18, self);
    return 0;
}
uint32_t __cdecl fdo_H21(uint32_t eaxIn, void* self, uint32_t a1) {
    lab::rec(21, self, eaxIn - a1);
    const uint32_t x = lab::ret32() % 8;
    if (x == 0) return eaxIn;
    if (x <= 2) return 0u;
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fdo_elems[lab::ret32() % 4]));
}
__declspec(naked) void fdo_M21() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          call fdo_H21
                                          add  esp, 12
                                          ret  4 } }
} // namespace

LAB_TEST(0x00490A70, 79, CCutSequenceList_FindDuplicateObject) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00490A70;
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t elems[4][0x20];
    for (int k = 0; k < 4; ++k) fdo_elems[k] = elems[k];
    lab::MockVT vt;
    vt.set(18, (void*)&fdo_M18);
    vt.set(21, (void*)&fdo_M21);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4; ++k) sc.add(elems[k], sizeof elems[k]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, elems[k], sizeof elems[k]);
        lab::putp(self, 0x11C, vt.slot);
        const uint32_t pool = c.rng.below(6) + 1;                                          // small key pool: duplicates and hits
        for (int k = 0; k < 4; ++k) lab::put32(elems[k], 0xC, c.rng.below(pool));
        const uint32_t key = (c.rng.below(5) == 0) ? 1000u + c.rng.below(5) : c.rng.below(pool);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CCutSequenceList_FindDuplicateObject(self, nullptr, key); });
    }
}
