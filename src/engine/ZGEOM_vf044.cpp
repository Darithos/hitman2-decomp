// ZGEOM vtable slot 44 -- 0x0043E5F0 -- "set if changed": compare two 6-dword blocks (a3 vs a4) and two 3-dword blocks (a5 vs a6); when both pairs are equal nothing happens,
// otherwise forward to vtable slots 42 and 43 and report "changed".
//
//   uint32_t __thiscall ZGEOM_vf044(ZGEOM* this, a1, a2, const uint32_t* a3, const uint32_t* a4, const uint32_t* a5, const uint32_t* a6, a7);   // RET 0x1C (7 args)
//
//   repe cmpsd ESI=a3, EDI=a4, ECX=6 -> equal -> repe cmpsd ESI=a5, EDI=a6, ECX=3 -> equal -> `xor al,al` -> EAX = a4 & 0xFFFFFF00 (EAX was loaded with a4 at entry)
//   else: this->vf42(a1, a3, a4, a7); this->vf43(a2, a5, a6, a7); `mov al,1` -> EAX = (EAX after vf43 & 0xFFFFFF00) | 1
//
// EAX AT THE RETs (R1): both paths write only AL. Equal path: bits 8..31 = a4 (the original's `mov eax,[esp+0x10]`). Changed path: bits 8..31 = vf43's EAX; vf43 is called through a
// pointer the original loads with EAX = a2 (`mov eax,[esp+0x20]; push ecx; push eax` right before the call), so a vf43 that leaves EAX untouched hands a2 back (callee-EAX rule):
// vf43 is called through a naked thunk that preloads EAX = a2 and EDX = the vtable (as in the original) and tail-jumps into the slot.
// The comparisons read dwords in order and stop at the first difference (rep cmpsd); only equality matters (the flags of the last compare).
// Verified in the function lab (tests/lab/ZGEOM_vf044.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = this, EDX = EAX preload, 4 stack args popped by the slot: mov eax,edx; mov edx,[ecx]; jmp [edx+0xAC]  (slot 43)
__declspec(naked) uint32_t __fastcall ZGEOM_vf044_CallVf43(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*a2*/, const uint32_t* /*a5*/, const uint32_t* /*a6*/, uint32_t /*a7*/) {
    __asm {
        mov  eax, edx
        mov  edx, [ecx]
        jmp  dword ptr [edx + 0ACh]
    }
}
bool ZGEOM_vf044_Eq(const uint32_t* s, const uint32_t* d, int n) {
    for (int i = 0; i < n; ++i)
        if (s[i] != d[i]) return false;
    return true;
}
} // namespace

uint32_t __fastcall ZGEOM_vf044(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, const uint32_t* a3, const uint32_t* a4, const uint32_t* a5, const uint32_t* a6,
                                uint32_t a7) {
    if (ZGEOM_vf044_Eq(a3, a4, 6) && ZGEOM_vf044_Eq(a5, a6, 3))
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a4)) & 0xFFFFFF00u;
    h2::vcall<void>(self, 42, a1, a3, a4, a7);
    const uint32_t r = ZGEOM_vf044_CallVf43(self, a2, a2, a5, a6, a7);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
