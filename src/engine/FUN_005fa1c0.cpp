// FUN_005fa1c0 -- 0x005FA1C0 -- enginedatabase.cpp: after a vf12 call, append two lists of ids to a record stream (12-byte records: tag, size 12, value) and clear both counts.
//
//   uint32_t __thiscall FUN_005fa1c0(void* this);      // plain RET, no stack argument (convention from the asm: `mov esi,ecx`, no stack read)
//
//   this.vf12();                                       // call [vt+0x30], no stack argument (the saved registers are not arguments); stored vtable of the class not identified
//   n1 = [this+0x8014] ;
//   for (i = 0; i < n1 ; ++i) {                        // signed `jl`; the count is RE-READ after every record (and the write pointer too)
//       w = [this+0x8021] ; [w] = 0x1001 ; [w+4] = 12 ; [w+8] = [this+0x14 + 4*i] ;
//       [this+0x8021] = [this+0x8021] + 12 ;           // re-read after the three stores
//       n1 = [this+0x8014] ;
//   }
//   n2 = [this+0x8018] ;
//   for (i = 0; i < n2 ; ++i) { same with tag 0x1002, source [this+0x4014 + 4*i], count [this+0x8018] }
//   [this+0x8014] = 0 ; [this+0x8018] = 0 ;
//   return n2 ;                                        // EAX = the last read of [this+0x8018]
//
// EAX at the RET = the last value read from [this+0x8018] (full dword). The vf12 result is not used.
// Verified in the function lab (tests/lab/FUN_005fa1c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa1c0(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 12);
    int32_t n = h2::rd<int32_t>(self, 0x8014);
    if (n > 0) {
        int32_t i = 0;
        uint32_t src = 0x14;
        do {
            void* w = h2::rdp(self, 0x8021);
            h2::wr<uint32_t>(w, 0, 0x1001u);
            h2::wr<uint32_t>(w, 4, 12u);
            h2::wr<uint32_t>(w, 8, h2::rd<uint32_t>(self, src));
            const uint32_t nw = h2::rd<uint32_t>(self, 0x8021) + 12u;
            n = h2::rd<int32_t>(self, 0x8014);
            ++i;
            src += 4u;
            h2::wr<uint32_t>(self, 0x8021, nw);
        } while (i < n);
    }
    n = h2::rd<int32_t>(self, 0x8018);
    if (n > 0) {
        int32_t i = 0;
        uint32_t src = 0x4014;
        do {
            void* w = h2::rdp(self, 0x8021);
            h2::wr<uint32_t>(w, 0, 0x1002u);
            h2::wr<uint32_t>(w, 4, 12u);
            h2::wr<uint32_t>(w, 8, h2::rd<uint32_t>(self, src));
            const uint32_t nw = h2::rd<uint32_t>(self, 0x8021) + 12u;
            n = h2::rd<int32_t>(self, 0x8018);
            ++i;
            src += 4u;
            h2::wr<uint32_t>(self, 0x8021, nw);
        } while (i < n);
    }
    h2::wr<uint32_t>(self, 0x8014, 0u);
    h2::wr<uint32_t>(self, 0x8018, 0u);
    return static_cast<uint32_t>(n);
}

} // namespace h2::impl
