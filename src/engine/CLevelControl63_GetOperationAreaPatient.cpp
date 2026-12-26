// CLevelControl63_GetOperationAreaPatient -- 0x00501900 -- CLevelControl63::GetOperationAreaPatient() (caller: CLevelControl63::Command 0x0050170B, `mov ecx,esi ; call`): forward the patient area
// to the object at this+0x6E through its virtual slot 71 (0x11C): obj->vf71(*(uint32_t*)(this+0x262), (uint16_t)*(this+0x289), 0). Returns that call's EAX.
//
//   uint32_t __thiscall CLevelControl63_GetOperationAreaPatient(void* this);    // plain RET, no stack argument; EAX = the virtual call's EAX (all 32 bits)
//
//   obj = this->ptr[0x6E];  w = *(uint16_t*)(this+0x289) (zero-extended: `xor esi,esi ; mov si,word`);  a = *(uint32_t*)(this+0x262);
//   return obj->vf71(a, w, 0);                   // `push 0 ; push esi ; push eax ; call [edx+0x11C]` : three stack arguments, RET 12 (0x0043E460 in the base classes)
//
// EAX (R1): obj is a pointer loaded from a field (any class), and the slot is entered with EAX = a (`mov eax,[eax+0x262]` is the last write before the call), so the call goes through a naked
// preload thunk and the slot's result is returned unchanged (the target 0x0043E460 returns without writing EAX when its lookup fails).
// Verified in the function lab (tests/lab/CLevelControl63_GetOperationAreaPatient.cpp): slot 71 is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; push c ; push b ; push a ; mov eax,a ; mov edx,[ecx] ; call [edx+0x11C]   -- virtual slot 71, three stack arguments (RET 12), entered with EAX = a
__declspec(naked) uint32_t __stdcall CLC63_VCall71(void* /*obj*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, [esp + 4]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  eax, [esp]
        mov  edx, [ecx]
        call dword ptr [edx + 11Ch]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CLevelControl63_GetOperationAreaPatient(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x289);
    const uint32_t a = h2::rd<uint32_t>(self, 0x262);
    return CLC63_VCall71(obj, a, w, 0u);
}

} // namespace h2::impl
