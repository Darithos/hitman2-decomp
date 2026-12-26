// FUN_005f1840 -- 0x005F1840 -- vtable method (slot 29 of the class with vtable 0x00661C08, data ref 0x00661C7C): ask the child object at this+0x63BD for its value (virtual slot 2) and return it
// offset by a1 in *a3, with a2 in *a4.
//
//   uint32_t __thiscall FUN_005f1840(void* this, uint32_t a1, uint32_t a2, uint32_t* a3, uint32_t* a4, uint32_t a5, uint32_t a6);   // RET 0x18: SIX stack arguments (a5, a6 are never read)
//
//   child = [this+0x63BD];
//   if (!child) return 0;                              // `xor al,al ; ret 0x18`: only AL written -> EAX = (caller's EAX & 0xFFFFFF00) = (entryEax & 0xFFFFFF00)
//   r = child.vf2();                                   // call [vt+8], ECX = child, nothing pushed, EAX = the vtable pointer at the call; result left in EAX
//   *a3 = r + a1;   *a4 = a2;                          // in this order (a3 and a4 may alias)
//   return (a2 & 0xFFFFFF00) | 1;                      // `mov eax,[esp+8](a2) ; mov [edx],eax ; mov al,1`: EAX = a2 with AL = 1 (NOT the vf2 result)
//
// Callee-EAX (R1): the vf2 result only feeds *a3 (not our EAX) but its upper bits matter there; the callee of an unknown class may leave EAX untouched, so the call goes through a naked thunk
// that enters it with EAX = the child's vtable pointer (the lab mock is a pass-through that sometimes returns its entry EAX). EAX at the ret is a2-based, never the callee's.
// Verified in the function lab (tests/lab/FUN_005f1840.cpp; EaxThunk for the null path). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+8]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_005f1840_Vf2(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        call dword ptr [eax + 8]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f1840(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, uint32_t* a3, uint32_t* a4, uint32_t /*a5*/, uint32_t /*a6*/) {
    void* const child = h2::rdp(self, 0x63BD);
    if (child == nullptr) return entryEax & 0xFFFFFF00u;
    const uint32_t r = FUN_005f1840_Vf2(child);
    h2::wr<uint32_t>(a3, 0, r + a1);
    h2::wr<uint32_t>(a4, 0, a2);
    return (a2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
