// FUN_00524980 -- 0x00524980 -- ZHitmanActionStrangulate helper: call vf131 on the victim at this+0xC, test its flag 0x002003E9 (vf115); if set call vf408 and vf9 on it; mark byte [this+0x24] = 1.
//
//   uint32_t __thiscall FUN_00524980(void* this);                       // plain RET, no stack argument; EAX = the LAST virtual call's EAX, all of it (see Callee-EAX)
//
//   r1 = [this+0xC]->vf131();                                           // call [vt+0x20C], no stack argument
//   r2 = [this+0xC]->vf115(0x002003E9);                                 // call [vt+0x1CC], one stack argument; EAX at the call = r1 (`mov edx,[ecx]` leaves EAX alone)
//   if ((uint8_t)r2 != 0) {
//       r3 = [this+0xC]->vf408();                                       // call [vt+0x660], no stack argument
//       r4 = [this+0xC]->vf9();                                         // call [vt+0x24], no stack argument; EAX at the call = r3
//       byte [this+0x24] = 1; return r4;
//   }
//   byte [this+0x24] = 1; return r2;
//
// [this+0xC] is re-read before every call (4 times), as the original does. The receiver is a pointer loaded from memory (the strangulated actor, any class): arities are those of the pushes
// (0 / 1 / 0 / 0 arguments; the original never adjusts ESP, so every callee must pop exactly what was pushed).
// Callee-EAX: every one of the four results can reach EAX (r4, or r2 when the flag is clear), and a callee may leave EAX untouched or write only AL. Each call goes through a naked thunk that enters
// the callee with the original's EAX: the vtable pointer (`mov eax,[ecx]`) for vf131 and vf408, the previous call's result for vf115 and vf9 (they load EDX instead of EAX).
// Callers: Update (2 sites), FUN_00524C30.
// Verified in the function lab (tests/lab/FUN_00524980.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,[ecx] ; call [eax+0x20C]
__declspec(naked) uint32_t __stdcall F4980_Call131(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 20Ch]
        ret  4
    }
}
// mov edx,[ecx] ; push a1 ; call [edx+0x1CC]   (EAX = the previous result)
__declspec(naked) uint32_t __stdcall F4980_Call115(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 0Ch]
        call dword ptr [edx + 1CCh]
        ret  0Ch
    }
}
// mov eax,[ecx] ; call [eax+0x660]
__declspec(naked) uint32_t __stdcall F4980_Call408(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 660h]
        ret  4
    }
}
// mov edx,[ecx] ; call [edx+0x24]   (EAX = the previous result)
__declspec(naked) uint32_t __stdcall F4980_Call9(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 24h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00524980(void* self, void* /*edx*/) {
    const uint32_t r1 = F4980_Call131(h2::rdp(self, 0x0C));
    const uint32_t r2 = F4980_Call115(h2::rdp(self, 0x0C), r1, 0x002003E9u);
    if ((r2 & 0xFFu) == 0u) {
        h2::wr<uint8_t>(self, 0x24, 1u);
        return r2;
    }
    const uint32_t r3 = F4980_Call408(h2::rdp(self, 0x0C));
    const uint32_t r4 = F4980_Call9(h2::rdp(self, 0x0C), r3);
    h2::wr<uint8_t>(self, 0x24, 1u);
    return r4;
}

} // namespace h2::impl
