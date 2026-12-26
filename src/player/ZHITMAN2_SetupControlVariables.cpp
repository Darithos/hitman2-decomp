// ZHITMAN2_SetupControlVariables -- 0x00520AD0 -- (re)initialise ZHITMAN2's control variables: optionally leave first-person mode, optionally refresh the camera and copy a dword of g_pSysInterface.
//
//   uint32_t __thiscall ZHITMAN2_SetupControlVariables(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX: see below
//
//   if (a1 == 1) r = 0x00521180(this);                                  // OnExitFirstPersonMode: __thiscall, plain RET (reads ECX), result kept in EAX
//   if (a2 == 1) {
//       this->vf225();                                                  // call [vt+0x384], no stack argument (slot target 0x00471010, plain RET); result dead (overwritten below)
//       sys = [0x006A8C64];                                             // g_pSysInterface, read AFTER the virtual call, used unchecked
//       if (this+0xD7A != sys+0x38) *(uint32_t*)(this+0xD7A) = *(uint32_t*)(sys+0x38);   // unaligned dword copy, skipped when both addresses are the same
//       return sys + 0x38;                                              // EAX = `lea eax,[ecx+0x38]`: the ADDRESS, all of EAX
//   }
//   return r;                                                           // a1 == 1: the result of 0x00521180; else the CALLER's EAX untouched
//
// EAX: the original never writes EAX on the path (a1 != 1, a2 != 1), so it returns the caller's EAX: `entryEax` (second parameter; the hook stub copies the caller's EAX into EDX).
// Callee-EAX: 0x00521180 returns after `mov al,..` paths (when [this+0x125E] is 0 it leaves EAX bits 8..31 untouched) and after a virtual call, so it is called through a naked
// thunk that enters it with the original's EAX at that point = the caller's EAX (`entryEax`); the lab mock is a naked pass-through that logs the entry EAX.
// Caller: FUN_00520950 (push, push, call). Global read: 0x006A8C64 (pointer, used unchecked).
// Verified in the function lab (tests/lab/ZHITMAN2_SetupControlVariables.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl SCV_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall SCV_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call SCV_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// 0x00521180 with ECX = self and EAX = the caller's EAX at the call (the original does not touch EAX before `call 0x00521180`)
__declspec(naked) uint32_t __stdcall SCV_Call521180(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        push 0x00521180
        call SCV_ResEdx
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_SetupControlVariables(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2) {
    uint32_t eax = entryEax;
    if (a1 == 1u) eax = SCV_Call521180(self, entryEax);
    if (a2 == 1u) {
        h2::vcall<uint32_t>(self, 225);
        uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
        uint8_t* const dst = static_cast<uint8_t*>(self) + 0xD7A;
        if (dst != src) h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(src, 0));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
    }
    return eax;
}

} // namespace h2::impl
