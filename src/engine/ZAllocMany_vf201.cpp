// ZAllocMany vtable slot 201 -- 0x00498750 -- set the geometry pointer at this+0x6E: when it changes, release the old one (vf30), store the converted reference at this+0x48 and the new
// value at this+0x6E and this+0x62.
//
//   uint32_t __thiscall ZAllocMany_vf201(ZAllocMany* this, uint32_t geomPtr);   // RET 4; returns "true": AL = 1, EAX bits 8..31 = see below
//
// old = this->0x6E (unaligned dword);
// if (geomPtr != old) {
//     if (old != 0) this.vf30();                                       // call [vtable+0x78], no stack args, result ignored (EAX is overwritten below)
//     r = 0x00424310([[0x006A8C64] + 0x98] /*ECX*/, geomPtr);          // GeomPtrToRef, __thiscall, 1 stack arg; g_pSysInterface is a global POINTER, used unchecked
//     this->0x48 = r;  this->0x6E = geomPtr;  this->0x62 = geomPtr;
// }
// return (EAX & 0xFFFFFF00) | 1;                                       // `mov al,1`: only AL is written
// EAX AT THE RET: the function never returns the caller's EAX (`mov eax,[esi+0x6E]` comes first). `mov al,1` keeps bits 8..31 of what EAX held: `old` (== geomPtr) when nothing changed,
// else the result r of 0x00424310. Callee-EAX: 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`; 0x004283E0 / 0x00428370 write the full EAX on every path, so a plain call keeps r.
// The result of vf30 is overwritten by that call. So: return uint32_t, not bool.
// Global read: 0x006A8C64 (pointer, used unchecked). Verified in the function lab (tests/lab/ZAllocMany_vf201.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf201(void* self, void* /*edx*/, uint32_t geomPtr) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x6E);
    if (geomPtr != eax) {
        if (eax != 0) h2::vcall<uint32_t>(self, 30);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        eax = h2::callThis<uint32_t>(0x00424310, helper, geomPtr);
        h2::wr<uint32_t>(self, 0x48, eax);
        h2::wr<uint32_t>(self, 0x6E, geomPtr);
        h2::wr<uint32_t>(self, 0x62, geomPtr);
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
