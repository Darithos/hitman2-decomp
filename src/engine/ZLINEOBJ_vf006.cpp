// ZLINEOBJ vtable slot 6 -- 0x004C07B0 -- load from a save-game stream: the int at +0x12C, then the ZCHAROBJ part, then (when that succeeded) the string pointer at +0x128; free an empty string.
//
//   uint32_t __thiscall ZLINEOBJ_vf006(ZLINEOBJ* this, ZLoadGame* stream);        // RET 4; AL = the 0x004BAF00 result, bits 8..31 documented below
//
// callThis(0x0042BDE0, stream, this + 0x12C);               // ZLoadGame::operator>>(int*), __thiscall on the stream, RET 4 (result not used)
// ok = AL(callThis(0x004BAF00, this, stream));              // ZCHAROBJ_vf006 (loads its own fields), RET 4; the original keeps AL in BL
// if (ok != 0) callThis(0x0042BFA0, stream, this + 0x128);  // operator>>(char**): reads/allocates the string and stores the pointer at this+0x128
// e = dword[this+0x128];                                    // READ after the calls; dereferenced WITHOUT a null check (a null pointer faults in the original too)
// if (byte[e] == 0) { e = callCdecl(0x004029D0, e);  dword[this+0x128] = 0; }     // empty string: free it (cdecl, one stack argument), clear the field; e = the free's result
// return (e & 0xFFFFFF00) | ok;                             // `mov al,bl` after the free: only AL is written
//
// EAX AT THE RET (callee-EAX rule): bits 8..31 come from EAX at that point = the pointer loaded from this+0x128 (no free), or the 0x004029D0 result (free; it is entered with a non-null pointer,
// for which neither the allocator slot it calls nor the CRT free it falls back to return the EAX they are entered with: see ZLINEOBJ_vf151). The remaining low byte is BL = the AL of the
// 0x004BAF00 result. Plain calls are exact. Verified in the function lab (tests/lab/ZLINEOBJ_vf006.cpp), full EAX compared. Not hooked into the game.
// Not driven in the lab: this+0x128 == 0 after the reads (the original dereferences it: page 0 cannot be mapped).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf006(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x12C);
    const uint32_t ok = h2::callThis<uint32_t>(0x004BAF00, self, stream) & 0xFFu;
    if (ok != 0u) h2::callThis<uint32_t>(0x0042BFA0, stream, static_cast<uint8_t*>(self) + 0x128);
    uint32_t e = rd<uint32_t>(self, 0x128);
    if (rd<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(e)), 0) == 0u) {
        e = h2::callCdecl<uint32_t>(0x004029D0, e);
        wr<uint32_t>(self, 0x128, 0u);
    }
    return (e & 0xFFFFFF00u) | ok;
}

} // namespace h2::impl
