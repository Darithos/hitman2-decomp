// FUN_00429aa0 -- 0x00429AA0 -- geombuffer.cpp: expand the run-length list of table entry `idx` into the dword array `out` and append the chain of 3-dword records hanging off the entry.
//
//   uint32_t __thiscall FUN_00429aa0(void* this, uint32_t* out, uint32_t idx);   // RET 8 (convention from the asm: ECX read first, two stack arguments: out = [esp+4], idx = [esp+8])
//
//   e = [this+0x1D] + idx*4 ;  head = [e] ;  p = e + 4 ;  n = 0 ;
//   do {                                                      // each dword v: low bit 1 = last entry of the run, bit 1 = range
//       v = [p] ; p += 4 ; x = v & ~7 ; out[n++] = x ;
//       if (v & 2) { lim = [p] & ~7 ; x += 0x70 ; if (x < lim) do { out[n++] = x ; lim = [p] & ~7 ; x += 0x70 ; } while (x < lim) ; }     // unsigned jnc / jc; [p] re-read each step
//   } while (!(v & 1)) ;                                      // `not dl ; test dl,1 ; jnz`
//   if (out[0] == 0) n = 0 ;  start = n ;
//   if (head != 0) { q = head ; w = out + n ;
//       do { w[0] = q[0] ; w[1] = q[1] ; w[2] = q[2] ; q = q->next [q+0xC] ; w += 3 ; n += 3 ; } while (q != 0) ;
//       if (w[-1] == 0) { --n ; if (w[-2] == 0) --n ; }       // trailing zero dwords of the last record are not counted
//   }
//   return ((n - start) << 16) | start ;                      // EAX in full
//
// Padding inside the size: pad 00429ABA(6 bytes, `lea ebx,[ebx]`), pad 00429ADF(1, `nop`), pad 00429B09(7, `lea esp,[esp]`), all executed by the original, not reproduced.
// Verified in the function lab (tests/lab/FUN_00429aa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429aa0(void* self, void* /*edx*/, uint32_t* out, uint32_t idx) {
    const uint32_t tab = h2::rd<uint32_t>(self, 0x1D);
    const uint32_t e = tab + idx * 4u;
    const uint32_t head = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0);
    uint32_t p = e + 4u;
    uint32_t n = 0u;
    uint32_t v;
    do {
        v = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
        p += 4u;
        uint32_t x = v & 0xFFFFFFF8u;
        out[n] = x;
        ++n;
        if ((v & 2u) != 0u) {
            uint32_t lim = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0) & 0xFFFFFFF8u;
            x += 0x70u;
            if (x < lim) {
                do {
                    out[n] = x;
                    lim = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0) & 0xFFFFFFF8u;
                    x += 0x70u;
                    ++n;
                } while (x < lim);
            }
        }
    } while ((v & 1u) == 0u);
    if (out[0] == 0u) n = 0u;
    const uint32_t start = n;
    if (head != 0u) {
        uint32_t q = head;
        uint32_t w = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) + n * 4u;
        do {
            const void* qp = reinterpret_cast<const void*>(static_cast<uintptr_t>(q));
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(w)), 0, h2::rd<uint32_t>(qp, 0));
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(w)), 4, h2::rd<uint32_t>(qp, 4));
            h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(w)), 8, h2::rd<uint32_t>(qp, 8));
            q = h2::rd<uint32_t>(qp, 0xC);
            w += 12u;
            n += 3u;
        } while (q != 0u);
        if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(w)), static_cast<uintptr_t>(-4)) == 0u) {
            --n;
            if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(w)), static_cast<uintptr_t>(-8)) == 0u) --n;
        }
    }
    return ((n - start) << 16) | start;
}

} // namespace h2::impl
