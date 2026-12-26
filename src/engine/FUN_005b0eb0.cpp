// FUN_005b0eb0 -- 0x005B0EB0 -- ccom.cpp: find the entry of the 18-entry table at 0x006997D8 (stride 0x14) whose first dword is 0x0D, then forward the call to virtual slot 43 of this.
//
//   uint32_t __thiscall FUN_005b0eb0(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10
//
//   entry = 0 ; for (i = 0 ; i < 18 ; ++i) if (table[i].dword0 == 0x0D) { entry = 0x006997D0 + i * 0x14 ; break ; }     // found: &table[i] - 8 (the table starts at 0x006997D8)
//   return this.vf43(a1, a2, entry, a4, a3) ;       // call [[this]+0xAC], FIVE stack arguments pushed (a3, a4, entry, a2, a1; the callee pops 0x14), ECX = this; EAX at the call = a1
//
// Slot 43 = 0xAC / 4 of the vtable that [this] holds (read through `this`, no constructor store involved).
// Callee-EAX rule: the result of the virtual call is the result of this function and the slot target is unknown (any subclass), so the call goes through a naked preload thunk
// that enters the callee with EAX = a1 like the original (the last `mov eax,[esp+..] ; push eax` leaves a1 in EAX).
// Verified in the function lab (tests/lab/FUN_005b0eb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov edx,[ecx] ; push a3 ; push a4 ; push entry ; push a2 ; push a1 ; mov eax,a1 ; call [edx+0xAC]
__declspec(naked) uint32_t __stdcall B0EB0_Call43(void* /*self*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*entry*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x20]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        mov  eax, [esp]
        call dword ptr [edx + 0xAC]
        ret  0x18
    }
}
} // namespace

uint32_t __fastcall FUN_005b0eb0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    uint32_t entry = 0;
    uint32_t addr = 0x006997D8;
    for (uint32_t i = 0; addr != 0x00699940; addr += 0x14, ++i) {
        if (h2::g<uint32_t>(addr) == 0xD) {
            entry = 0x006997D0 + i * 0x14;
            break;
        }
    }
    return B0EB0_Call43(self, a1, a2, a3, a4, entry);
}

} // namespace h2::impl
