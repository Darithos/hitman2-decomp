// CLevelControl02_LoadInit -- 0x004FA1F0 -- CLevelControl02 (c0_2.cpp): after a load, ask the engine object [g_pSysInterface+0x98] twice through 0x004206E0 (a script/string lookup: four stack
// arguments, RET 16) and keep the first result in the word this+0x261.
//
//   uint32_t __thiscall CLevelControl02_LoadInit(void* this);       // plain RET, no stack argument; EAX = the second 0x004206E0 result (all of EAX)
//
//   sys = g_pSysInterface (0x006A8C64);  ecx = [sys+0x98];
//   r1 = 0x004206E0(ecx, 0x0068C80C, 0, 0x0068C92C, 0xAC);          // entered with EAX = sys
//   *(uint16_t*)(this+0x261) = (uint16_t)r1;
//   ecx = [[g_pSysInterface]+0x98]                                   // the global is re-read
//   r2 = 0x004206E0(ecx, 0x0068C720, 0, 0x0068C92C, 0xAD);          // entered with EAX = r1
//   return r2;
//
// Callee-EAX: 0x004206E0 can leave EAX partly untouched (it ends `mov ax,si` on one path), so both calls go through a naked preload thunk with the original's EAX at the call (the first
// call: the g_pSysInterface pointer, the second: the first result). Verified in tests/lab/CLevelControl02_LoadInit.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; push d,c,b,a ; mov eax,eaxIn ; call edx   -- a __thiscall callee with FOUR stack arguments (RET 16) that may return without writing EAX
__declspec(naked) uint32_t __stdcall CLC02LI_CallThisEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/, uint32_t /*eaxIn*/) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  eax, [esp + 44]
        mov  edx, [esp + 20]
        mov  ecx, [esp + 24]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall CLevelControl02_LoadInit(void* self, void* /*edx*/) {
    void* const sys1 = h2::gp(0x006A8C64);
    void* const eng1 = h2::rdp(sys1, 0x98);
    const uint32_t r1 = CLC02LI_CallThisEax4(h2::resolveCall(0x004206E0), eng1, 0x0068C80Cu, 0u, 0x0068C92Cu, 0xACu, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys1)));
    h2::wr<uint16_t>(self, 0x261, static_cast<uint16_t>(r1));
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return CLC02LI_CallThisEax4(h2::resolveCall(0x004206E0), eng2, 0x0068C720u, 0u, 0x0068C92Cu, 0xADu, r1);
}

} // namespace h2::impl
