// ZPathfinder3_Setup -- 0x00598F40 -- register a name/size block with the engine object and keep the returned 16-bit handle at this+0x90 (zpathfinder3.cpp).
//
//   uint32_t __thiscall ZPathfinder3_Setup(void* this);              // plain RET, no stack argument; EAX = the callee's EAX (see below)
//
//   sys = [0x006A8C64]                                 // g_pSysInterface (pointer global, read once, not tested for null)
//   eax = 0x004206E0(ecx = [sys+0x98], 0x006869D4, 0, 0x00696650, 0x2250)    // thiscall, RET 0x10 (4 stack arguments; pushed 0x2250, 0x696650, 0, 0x6869D4: the last pushed is the first)
//   [this+0x90] = (uint16_t) eax                       // `mov word ptr [esi+0x90],ax`
//   return eax ;                                       // EAX is the callee's, untouched by the word store
//
// CALLEE-EAX: 0x004206E0 ends `mov ax,bx ; ... ret 0x10` (only AX is written at the end: the upper 16 bits are whatever the callee had in EAX). EAX at the CALL is the sysif pointer
// (`mov eax,[0x6A8C64]` and `mov ecx,[eax+0x98]` keeps it), so the call goes through a naked preload thunk that enters the callee with that EAX; the lab mock is a naked pass-through that
// sometimes returns its entry EAX unchanged. The constants 0x00696650 / 0x006869D4 are addresses inside the exe (address-of immediates, passed as plain numbers).
// Verified in the function lab (tests/lab/ZPathfinder3_Setup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push d ; push c ; push b ; push a ; call fn   -- a __thiscall original with FOUR stack arguments (RET 0x10), entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall ZPathfinder3_Setup_CallEax4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    __asm {
        push dword ptr [esp + 28]        // d
        push dword ptr [esp + 28]        // c
        push dword ptr [esp + 28]        // b
        push dword ptr [esp + 28]        // a
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZPathfinder3_Setup(void* self, void* /*edx*/) {
    const uint32_t sysBits = h2::g<uint32_t>(0x006A8C64);
    const uint32_t ecxv = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(sysBits)), 0x98);
    const uint32_t r = ZPathfinder3_Setup_CallEax4(h2::resolveCall(0x004206E0), ecxv, sysBits, 0x006869D4u, 0u, 0x00696650u, 0x2250u);
    h2::wr<uint16_t>(self, 0x90, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
