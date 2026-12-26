// FUN_005ef100 -- 0x005EF100 -- vtable method (slot 115 of the class with vtable 0x00661810; data refs 0x006615EC, 0x006619DC): if the offset `a` is non-zero, pass the pointer
// this->[0x4A04] + a to slot 114.
//
//   uint32_t __thiscall FUN_005ef100(void* this, uint32_t a);   // RET 4; EAX = 0 (= a) when a == 0, otherwise the result of the virtual call
//
//   if (a == 0) return 0;                               // EAX = a = 0 (`mov eax,[esp+4]`, never rewritten)
//   return this.vf114([this+0x4A04] + a);               // vtable read first ([ecx]), then the field; call [vt+0x1C8], ECX = this, one stack argument (slot target 0x005EEA00: RET 4); EAX = a at the call
//
// Callee-EAX (R1): the slot's result reaches EAX and a virtual callee may return without writing EAX (then EAX = a, still loaded from the argument), so the call goes through a naked
// preload thunk that enters the slot with EAX = a like the original.
// Verified in the function lab (tests/lab/FUN_005ef100.cpp: naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,a ; mov edx,[ecx] ; push arg ; call [edx+0x1C8]
__declspec(naked) uint32_t __stdcall FUN_005ef100_Call1C8(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 1C8h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005ef100(void* self, void* /*edx*/, uint32_t a) {
    if (a == 0u) return 0u;
    return FUN_005ef100_Call1C8(self, a, h2::rd<uint32_t>(self, 0x4A04) + a);
}

} // namespace h2::impl
