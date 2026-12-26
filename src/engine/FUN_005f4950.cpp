// FUN_005f4950 -- 0x005F4950 -- stop the DirectSound buffer at this+0x63CA, if there is one (IDirectSoundBuffer::Stop, slot 18). Returns the HRESULT, or 0 without a buffer.
//
//   uint32_t __thiscall FUN_005f4950(void* this);                   // plain RET, no stack argument; EAX = Stop's result, or 0
//
//   obj = [this+0x63CA] ; if (!obj) return 0 ;         // `test eax,eax ; jz ret`: EAX = 0 exactly
//   return obj->Stop();                                // `mov ecx,[eax] ; push eax ; call [ecx+0x48]` (COM, __stdcall, obj on the stack, RET 4), ECX = the vtable pointer, EAX = obj at the call
// EAX AT THE RET: the call's result stays in EAX. A COM method (or any class's override of the slot) may return without writing EAX, which hands back obj (EAX = obj at the call), so the call
// goes through a naked thunk that enters the slot with ECX = [obj] and EAX = obj like the original; the lab mock is a naked pass-through.
// No direct caller: referenced only from the vtable cell 0x00661FB0. Verified in the function lab (tests/lab/FUN_005f4950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,obj ; mov ecx,[eax] ; push eax ; call [ecx+0x48]
__declspec(naked) uint32_t __stdcall F4950_Stop(void* /*obj*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [eax]
        push eax
        call dword ptr [ecx + 0x48]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005f4950(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0x63CA);
    if (!obj) return 0u;
    return F4950_Stop(obj);
}

} // namespace h2::impl
