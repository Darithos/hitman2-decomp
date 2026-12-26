// CLevelControl63_CharacterKilled -- 0x005018B0 -- CLevelControl63::CharacterKilled(a, b) (vtable slot 45 of the vtable the constructor stores, 0x006566D0): run the base-class handler
// 0x00506FB0 with both arguments, look up the geometry/object for `a` (0x00424330 on [g_pSysInterface]+0x98, one argument, RET 4), call its virtual slot 9 (no arguments), and when
// `a == this->0x275` send this->vf58(0x0068D6B0).
//
//   uint32_t __thiscall CLevelControl63_CharacterKilled(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the last virtual call's EAX (all 32 bits)
//
//   0x00506FB0(this, a, b);                       // __thiscall, two stack arguments (RET 8); result dead (EAX is overwritten by the lookup)
//   o = 0x00424330(eng, a);                       // `mov ecx,[ecx+4] ; jmp 0x00428470` (RET 4): a full-EAX object pointer, dereferenced unchecked
//   r = o.vf9();                                  // call [vt+0x24], no arguments; entered with EAX = o, EDX = vtable (receiver is a loaded pointer: any class)
//   if (a != this->0x275) return r;               // EAX = the slot-9 call's result
//   return this->vf58(0x0068D6B0);                // call [vt+0xE8], one argument (RET 4: slot 58 of the vtable 0x006566D0 is 0x005084C0, RET 4); entered with EAX = [this] (the vtable)
//
// Callee-EAX rule: both virtual calls' results reach EAX and a derived class can leave EAX alone, so both go through naked preload thunks (entry EAX as in the original) and the lab mocks
// are naked pass-throughs returning their entry EAX unchanged / AL replaced / random. Slot 58 is computed from the stored vtable 0x006566D0 (FUN_00501d20 stores it; its slot 1 is
// CLevelControl63's scalar deleting destructor 0x00501D70). The `cmp edi,[esi+0x275]` re-reads this+0x275 after the calls (a dword at an odd offset).
// No direct caller (vtable slot only). Verified in the function lab (tests/lab/CLevelControl63_CharacterKilled.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,ecx ; mov edx,[ecx] ; call [edx+0x24]        -- slot 9, no arguments, entered with EAX = obj, EDX = the vtable pointer
__declspec(naked) uint32_t __stdcall CLC63CK_VCall9(void* /*obj*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 24h]
        ret  4
    }
}
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0xE8]            -- slot 58, one argument (RET 4), entered with EAX = the vtable pointer
__declspec(naked) uint32_t __stdcall CLC63CK_VCall58(void* /*obj*/, const void* /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0E8h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall CLevelControl63_CharacterKilled(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x00506FB0, self, a, b);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, eng, a)));
    const uint32_t r = CLC63CK_VCall9(o);
    if (a != h2::rd<uint32_t>(self, 0x275)) return r;
    return CLC63CK_VCall58(self, h2::gaddr(0x0068D6B0));
}

} // namespace h2::impl
