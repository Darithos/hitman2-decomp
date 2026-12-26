// SSaveBuffer_FreeData -- 0x0042AAC0 -- free the data pointer of a save buffer through its owner's release function (called by FreeAll at 0x0042AD0B: `lea ecx,[eax+4] ; call`).
//
//   uint32_t __thiscall SSaveBuffer_FreeData(void* this);            // plain RET, no stack argument; EAX = see below
//
//   p = [this] ;
//   if (p == 0) return 0 ;                               // EAX = the loaded 0
//   return 0x0042ACA0(ECX = [this+0xC], p) ;             // __thiscall, one stack argument (RET 4): `mov ecx,[ecx+0xC] ; push eax ; call`
//
// Callee-EAX (R1): 0x0042ACA0 starts `mov ecx,[ecx+4] ; test ecx,ecx ; mov eax,[esp+4]` and writes EAX before every return (its result is a CRT call's EAX), so nothing of the caller's EAX
// survives and no preload is needed (read from its asm).
// Verified in the function lab (tests/lab/SSaveBuffer_FreeData.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall SSaveBuffer_FreeData(void* self, void* /*edx*/) {
    const uint32_t p = h2::rd<uint32_t>(self, 0);
    if (p == 0u) return 0u;
    void* const owner = h2::rdp(self, 0xC);
    return h2::callThis<uint32_t>(0x0042ACA0, owner, p);
}

} // namespace h2::impl
