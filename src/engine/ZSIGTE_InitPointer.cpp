// ZSIGTE_InitPointer -- 0x004A2660 -- sigtecon.cpp: ask the object passed as the ONLY (stack) argument, through its slot 115 (+0x1CC) with the argument 0x200011, whether to set up a pointer;
// when the answer's AL is non-zero, call its slot 130 (+0x208) with the address of a 12-byte buffer holding three floats 0.015 (0x3C75C28F each).
//
//   uint32_t __stdcall ZSIGTE_InitPointer(void* obj);   // RET 4, no ECX read (obj is a stack argument); written as __fastcall(ecx, edx, obj)
//   r = obj->vf115(0x200011);                            // `mov eax,[esi] ; push 0x200011 ; mov ecx,esi ; call [eax+0x1cc]` (EAX = the vtable pointer at the call)
//   if (AL(r) == 0) return r;                            // EAX = the full result of the first call
//   buf[3] = {0x3C75C28F x3};  return obj->vf130(buf);   // `mov edx,[esi] ; lea eax,[esp+4] ; push eax ; mov ecx,esi ; call [edx+0x208]` (EAX = &buf at the call)
//   EAX at the ret = the result of the LAST virtual call in full; neither is followed by a write to EAX.
//
// Callee-EAX: both calls go through naked preload thunks that enter the callee with the original's EAX (vtable pointer / buffer address) because a slot target may return without writing EAX.
// The buffer is 12 bytes like the original's `sub esp,0xC` frame (the real callee may write all of it). Slots: vtable of the object's own class (slot = offset / 4, no constructor here).
// Verified in the function lab (tests/lab/ZSIGTE_InitPointer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push 0x200011 ; call [eax+0x1CC]
__declspec(naked) uint32_t __stdcall SigteInit_Call115(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0x200011
        call dword ptr [eax + 0x1CC]
        ret  4
    }
}
// mov ecx,obj ; mov eax,buf ; mov edx,[ecx] ; push eax ; call [edx+0x208]
__declspec(naked) uint32_t __stdcall SigteInit_Call130(void* /*obj*/, void* /*buf*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x208]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSIGTE_InitPointer(void* /*ecx*/, void* /*edx*/, void* obj) {
    uint32_t buf[3] = {0x3C75C28Fu, 0x3C75C28Fu, 0x3C75C28Fu};
    const uint32_t r = SigteInit_Call115(obj);
    if ((r & 0xFFu) == 0u) return r;
    return SigteInit_Call130(obj, buf);
}

} // namespace h2::impl
