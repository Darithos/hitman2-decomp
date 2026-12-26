// ZIKLNKOBJ vtable slot 235 -- 0x00471240 -- drive the sub-object at this+0x153: unless the byte at +0x136 is set, update it with (a1, a3..a6, a2) and mark the dword at +0x105 with 0x200000.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf235(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);     // RET 0x18; EAX is documented below
//
// b = byte[this+0x136];  if (b != 0) return <caller's EAX with AL = b>;                 // `mov al,[edi+0x136] ; test al,al ; jnz ret`: only AL is written -> entryEax
// sub = this + 0x153
// r = callThis(0x0046FE30, sub);                                // `mov eax,[ecx+0x35] ; test ; setl al` : AL = (dword [sub+0x35] < 0)
// if (AL(r) == 0) { r = callThis(0x0046FDD0, sub);              // `mov eax,[ecx+0x39] ; ret`
//                   if (r == a1) return r; }                    // the original compares the callee's EAX with a1 (EDX, loaded right after the first call) and leaves it in EAX
// callThis(0x0046FB50, sub, 0, 0, a1);                          // RET 12, result not used (EAX is rewritten by the next instruction)
// callThis(0x0046FC90, sub, a3, a4, a5, a6);                    // RET 16; the four dwords are copied by the original onto the stack (`sub esp,0x10`) from its own arguments 3..6
// if (dword[this+0x105] & 0x200000)                             // RE-READ after the calls
//     { r = callThis(0x0046FE30, sub);  if (AL(r) == 0) goto mark; }       // EAX stays that call's result
// r = callThis(0x0046FBC0, sub, a2, 0);                         // RET 8
// mark: dword[this+0x105] |= 0x200000;                          // read-modify-write of the CURRENT memory value (after the last call), unaligned
// return r;
//
// EAX AT THE RET (callee-EAX rule). Three kinds of path:
//   byte [this+0x136] != 0    EAX is never written except AL (`mov al,[edi+0x136]`): EAX = (caller's EAX & 0xFFFFFF00) | b  -> the second parameter is `entryEax` (the hook stub supplies it);
//   0x0046FDD0 == a1          EAX = the 0x0046FDD0 result (`mov eax,[ecx+0x39]`, full EAX);
//   otherwise                 EAX = the last of 0x0046FE30 / 0x0046FBC0 that ran. 0x0046FE30 writes all of EAX first (`mov eax,[ecx+0x35]` then `setl al`), 0x0046FBC0 writes all of EAX
//                             (`mov eax,[esp+0xc]`) before its first branch, so neither depends on the EAX it is entered with and plain calls are exact.
// Register contract of the original that the lab mocks honour: it does not reload ECX between the 0x0046FE30 and 0x0046FDD0 calls and keeps a1 in EDX across 0x0046FDD0 (both callees leave
// ECX/EDX alone); the reimplementation passes its arguments explicitly.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf235.cpp), full EAX compared, EAX entry value supplied through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf235(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    const uint8_t b = rd<uint8_t>(self, 0x136);
    if (b != 0u) return (entryEax & 0xFFFFFF00u) | b;
    void* const sub = static_cast<uint8_t*>(self) + 0x153;
    uint32_t r = h2::callThis<uint32_t>(0x0046FE30, sub);
    if ((r & 0xFFu) == 0u) {
        r = h2::callThis<uint32_t>(0x0046FDD0, sub);
        if (r == a1) return r;
    }
    h2::callThis<uint32_t>(0x0046FB50, sub, 0u, 0u, a1);
    h2::callThis<uint32_t>(0x0046FC90, sub, a3, a4, a5, a6);
    bool callBc0 = true;
    if ((rd<uint32_t>(self, 0x105) & 0x200000u) != 0u) {
        r = h2::callThis<uint32_t>(0x0046FE30, sub);
        if ((r & 0xFFu) == 0u) callBc0 = false;
    }
    if (callBc0) r = h2::callThis<uint32_t>(0x0046FBC0, sub, a2, 0u);
    wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) | 0x200000u);
    return r;
}

} // namespace h2::impl
