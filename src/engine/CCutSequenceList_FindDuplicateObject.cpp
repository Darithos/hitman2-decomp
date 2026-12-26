// CCutSequenceList_FindDuplicateObject -- 0x00490A70 -- search the cut-sequence list's object collection (embedded at this+0x11C, a class with virtual iterator slots) for an element whose
// dword at +0xC equals `key`; return that element, or 0.
//
//   uint32_t __thiscall CCutSequenceList_FindDuplicateObject(void* this, uint32_t key);    // RET 4; EAX = the element pointer (the vf21 result in full) or 0
//
//   list = this + 0x11C;  if (list == 0) return 0;                  // `lea esi,[ecx+0x11c] ; test esi,esi ; jz` (only for this = 0xFFFFFEE4, cannot be driven)
//   list.vf18(&it);                                                  // call [eax+0x48] (0x48/4 = 18), 1 stack arg = a 12-byte local iterator; result ignored
//   for (e = list.vf21(&it); e != 0; e = list.vf21(&it))            // call [edx+0x54] (0x54/4 = 21), 1 stack arg = &it; the vtable [list] is re-read before each call
//       if ([e + 0xC] == key) return e;
//   return 0;
//
// The iterator local is 12 bytes (`sub esp,0xC`). Callee-EAX: EAX at every vf21 call is &it (`lea eax,[esp+8]`), the callee class is unknown (virtual slot), so the call goes through a naked
// preload thunk (EAX = &it) and the lab mock is a naked pass-through that sometimes returns its entry EAX. The original starts its loop after a 1-byte alignment `nop` (00490A9F, executed on
// the fall-through) that this C++ does not reproduce.
// Verified in the function lab (tests/lab/CCutSequenceList_FindDuplicateObject.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,list ; mov eax,it ; mov edx,[ecx] ; push eax ; call [edx+0x54]    (EAX = &it at the call)
__declspec(naked) uint32_t __stdcall CSLFD_Call21(void* /*list*/, void* /*it*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push eax
        call dword ptr [edx + 0x54]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CCutSequenceList_FindDuplicateObject(void* self, void* /*edx*/, uint32_t key) {
    uint32_t it[3];
    const uintptr_t listAddr = reinterpret_cast<uintptr_t>(self) + 0x11Cu;
    if (listAddr == 0u) return 0u;
    void* const list = reinterpret_cast<void*>(listAddr);
    h2::vcall<uint32_t>(list, 18, reinterpret_cast<uint32_t>(it));
    uint32_t e = CSLFD_Call21(list, it);
    if (e == 0u) return 0u;
    for (;;) {
        if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 0xC) == key) return e;
        e = CSLFD_Call21(list, it);
        if (e == 0u) return 0u;
    }
}

} // namespace h2::impl
