// FUN_005b1df0 -- 0x005B1DF0 -- ccom.cpp: compact a buffer of variable-size records, dropping the records whose flag byte (record+4) is zero.
//
//   uint32_t __thiscall FUN_005b1df0(void* this);      // no stack argument, plain RET; EAX = the final walk offset (0 when nothing is kept)
//
//   Record: dword size at +0 (a walk step), byte flag at +4. this+8 = buffer pointer, this+0xC = used size.
//   rd = wr = 0 ;                                   // ESI / EDI
//   if (used != 0) do {
//       p = buf + rd ;  size = [p] ;  rd += size ;
//       if (p[4] != 0) { dst = buf + wr ; wr += size ; if (rd != wr) memmove(dst, p, size) ; }     // 0x005A1EF0, __cdecl, 3 stack args (add esp,0xC); buf re-read from this+8 every round
//   } while (rd < [this+0xC]) ;                     // used re-read every round
//   [this+0xC] = wr ;
//   EAX = 0 ; if (wr != 0) do { EAX += [buf + EAX] } while (EAX < wr) ;      // buf re-read from this+8
//   return EAX ;
//
// The size dword is a walk step: a zero size would loop forever in the original too (the test builds records of size >= 5).
// Verified in the function lab (tests/lab/FUN_005b1df0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b1df0(void* self, void* /*edx*/) {
    uint32_t wr = 0;
    uint32_t rdOff = 0;
    if (h2::rd<uint32_t>(self, 0xC) != 0) {
        do {
            const uint32_t buf = h2::rd<uint32_t>(self, 8);
            const uint32_t size = h2::rd<uint32_t>(reinterpret_cast<void*>(buf), rdOff);
            const uint32_t rec = buf + rdOff;
            rdOff += size;
            if (h2::rd<uint8_t>(reinterpret_cast<void*>(rec), 4) != 0) {
                const uint32_t dst = buf + wr;
                wr += size;
                if (rdOff != wr) h2::callCdecl<uint32_t>(0x005A1EF0, dst, rec, size);
            }
        } while (rdOff < h2::rd<uint32_t>(self, 0xC));
    }
    h2::wr<uint32_t>(self, 0xC, wr);
    uint32_t acc = 0;
    if (wr != 0) {
        const uint32_t buf = h2::rd<uint32_t>(self, 8);
        do {
            acc += h2::rd<uint32_t>(reinterpret_cast<void*>(buf), acc);
        } while (acc < wr);
    }
    return acc;
}

} // namespace h2::impl
