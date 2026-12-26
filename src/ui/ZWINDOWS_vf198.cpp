// ZWINDOWS vtable slot 198 -- 0x004BD100 -- update the state of the sub-object at this->+0x68 from the byte flag at +0x5F5 and a bool argument.
//
//   uint32_t __thiscall ZWINDOWS_vf198(ZWINDOWS* this, bool flag);           // RET 4; only the low byte of the argument is tested; callers read EAX (see below)
//
// S = this->+0x68 (re-read before every use, as in the original, in case S overlaps this).
//   S->+0x2C = (this->+0x5F5 != 0) ? 0 : 5
//   if (flag != 0 && this->+0x5F5 == 0) S->+0x44 |= 0x8000 else S->+0x44 &= ~0x8000     (+0x5F5 is read again for the second test)
//
// EAX at return (eax_task.md audit): only AL is written on every path (`mov al,[this+0x5F5]`, `mov al,[esp+4]`, and a second `mov al,[this+0x5F5]` when the
// flag byte is non-zero), so EAX = (U & 0xFFFFFF00) | AL with
//   U  = S, the dword [this+0x68] loaded into EAX before the store of 0, when the FIRST +0x5F5 read is non-zero (S is the value read before that store, even
//        when the store overlaps this+0x68);
//   U  = the CALLER's EAX on entry when the first +0x5F5 read is 0 (the store of 5 goes through EDX) -> `entryEax` (the hook stub copies the caller's EAX
//        into EDX for the functions whose second parameter is named `entryEax`);
//   AL = 0 when the low byte of the argument is 0, else the second read of +0x5F5 (which can be 0 if the store to S->+0x2C overlapped it).
// Verified in the function lab (tests/lab/ZWINDOWS_vf198.cpp), EAX compared on every path. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf198(void* self, uint32_t entryEax, uint32_t flag) {
    uint32_t hi;                                                   // EAX bits 8..31 at the ret
    if (rd<uint8_t>(self, 0x5F5) != 0) {
        void* const s = rdp(self, 0x68);
        hi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)) & 0xFFFFFF00u;
        wr<uint32_t>(s, 0x2C, 0);
    } else {
        hi = entryEax & 0xFFFFFF00u;
        wr<uint32_t>(rdp(self, 0x68), 0x2C, 5);
    }
    uint32_t al = 0;                                               // EAX bits 0..7 at the ret
    if ((flag & 0xFF) != 0) {
        al = rd<uint8_t>(self, 0x5F5);
        if (al == 0) {
            void* s = rdp(self, 0x68);
            wr<uint32_t>(s, 0x44, rd<uint32_t>(s, 0x44) | 0x8000u);
            return hi | al;
        }
    }
    void* s = rdp(self, 0x68);
    wr<uint32_t>(s, 0x44, rd<uint32_t>(s, 0x44) & 0xFFFF7FFFu);
    return hi | al;
}

} // namespace h2::impl
