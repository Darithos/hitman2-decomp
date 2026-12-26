// FUN_0046d120 -- 0x0046D120 -- (vtable slot at 0x0064817C, no direct caller) read one FLOAT record from an in-memory stream: check that the record fits, copy the dword at the read
// cursor to the float pointed to by the argument THROUGH THE x87 STACK and advance the cursor by 4.
//
//   uint32_t __thiscall FUN_0046d120(void* this, float* out);     // RET 4; EAX = this->cursor + 4 (the new cursor, `mov eax,[esi+8]` ... `add eax,4`, all of EAX)
//
//   if ([this+8] + 4 > [this+0xC]) { h = [0x006A8C88]; if (h) h() ; else INT3 }     // `cmp eax,ecx ; jbe` (unsigned) ; the handler's result is dead (EAX is reloaded below)
//   v = [ [this+8] ] ;                   // re-read of the cursor after the handler
//   *out = (float)v ;                    // `mov [esp+4],edx ; fld dword [esp+4] ; fstp dword [eax]`: a signalling NaN comes out quiet (bit 22 set)
//   eax = [this+8] + 4 ;                 // the cursor is read AGAIN after the float store (`out` may alias the object), then stored back
//   [this+8] = eax ;
//   return eax ;
//
// The FLD/FSTP pair runs in an __asm block (x87 status and tags as in the original). The handler is called with whatever ECX/EDX the loads left: it is assumed to be a `void(*)()` that
// reads no register and no stack argument (same assumption as CCheckVisible_dtor_CCheckVisible). After a null handler the INT3 falls through to the read.
// Verified in the function lab (tests/lab/FUN_0046d120.cpp), run at FNLAB_PC=24 and 53. Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046d120(void* self, void* /*edx*/, float* out) {
    if (h2::rd<uint32_t>(self, 8) + 4u > h2::rd<uint32_t>(self, 0xC)) {
        const uint32_t handler = h2::g<uint32_t>(0x006A8C88);
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(handler)();
        else __debugbreak();
    }
    volatile uint32_t bits = h2::rd<uint32_t>(h2::rdp(self, 8), 0);
    volatile uintptr_t dst = reinterpret_cast<uintptr_t>(out);
    __asm {
        fld  dword ptr [bits]
        mov  edx, dst
        fstp dword ptr [edx]
    }
    const uint32_t eax = h2::rd<uint32_t>(self, 8) + 4u;
    h2::wr<uint32_t>(self, 8, eax);
    return eax;
}

} // namespace h2::impl
