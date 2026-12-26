// ZLINEOBJ vtable slot 5 -- 0x004C0740 -- save to a save-game stream: the int at +0x12C, then the ZCHAROBJ part (with the field at +0x9C temporarily replaced by the string pointer at +0x128), then the string.
//
//   uint32_t __thiscall ZLINEOBJ_vf005(ZLINEOBJ* this, ZSaveGame* stream);       // RET 4; AL = 1 on success (EAX documented below)
//
// v12c = dword[this+0x12C];  v128 = dword[this+0x128];  saved = dword[this+0x9C];      // read in this order
// dword[this+0x9C] = v128;                                  // the ZCHAROBJ part writes the field at +0x9C, so it sees the string pointer
// callThis(0x0042BDC0, stream, v12c);                       // ZSaveGame::operator<<(int), __thiscall on the stream, RET 4 (result not used)
// r = callThis(0x004BAE70, this, stream);                   // ZCHAROBJ_vf005 (saves its own fields), RET 4; only its AL is tested
// dword[this+0x9C] = saved;                                 // restored on BOTH outcomes (the `mov` sits between the test and the branch)
// if (AL(r) == 0) return r;                                 // EAX = the full 0x004BAE70 result (its AL is 0)
// p = dword[this+0x128];                                    // RE-READ after the calls
// r2 = callThis(0x0042BF00, stream, p != 0 ? p : 0x006A537C);        // operator<<(const char*): the stored string, or the static (empty) string 0x006A537C when null
// return (r2 & 0xFFFFFF00) | 1;                             // `mov al,1`: only AL is written, bits 8..31 stay those of the operator<< result
//
// EAX AT THE RET (callee-EAX rule): the AL==0 exit returns the 0x004BAE70 result unchanged. The final value is the 0x0042BF00 result with AL replaced; 0x0042BF00 sets EAX = ESI (the stream) on
// both of its returns (`mov eax,esi`), and 0x004BAE70 writes EAX on every path (its first ret returns the 0x004B98F0 result, whose chain starts with calls; its others end `mov al,1` over the
// 0x0042BF00 result) and does not return the EAX it is entered with (tools/audit_callee_eax.py: not leaky), so plain calls are exact. Verified in the function lab
// (tests/lab/ZLINEOBJ_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t v12c = rd<uint32_t>(self, 0x12C);
    const uint32_t v128 = rd<uint32_t>(self, 0x128);
    const uint32_t saved = rd<uint32_t>(self, 0x9C);
    wr<uint32_t>(self, 0x9C, v128);
    h2::callThis<uint32_t>(0x0042BDC0, stream, v12c);
    const uint32_t r = h2::callThis<uint32_t>(0x004BAE70, self, stream);
    wr<uint32_t>(self, 0x9C, saved);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t p = rd<uint32_t>(self, 0x128);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BF00, stream, p != 0u ? p : 0x006A537Cu);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
