// FUN_00424be0 -- 0x00424BE0 -- string-equality helper of enginedatabase.cpp: compare two strings given as pointers to char pointers (`char** a, char** b`); true when equal.
//
//   uint32_t __stdcall FUN_00424be0(const char** a, const char** b);      // RET 8, ECX never read (a free function); EAX see below
//
//   pa = *a;  pb = *b;                              // (the original reads *b first, then *a: no stores, order not observable)
//   loop: ca = *pa; cb = *pb; if (ca != cb) goto differ; if (ca == 0) goto equal; compare the next byte the same way; advance by 2 (the loop is unrolled by two)
//   equal:  EAX = 1                                  (`xor eax,eax ; xor ecx,ecx ; test eax,eax ; setz cl ; mov al,cl`: EAX = 0 then AL = 1)
//   differ: `sbb eax,eax ; sbb eax,-1` leaves EAX = +1 (ca > cb, unsigned) or -1 (ca < cb); `setz cl` then gives cl = 0 and `mov al,cl` writes only AL:
//           EAX = 0x00000000 when ca > cb, 0xFFFFFF00 when ca < cb (unsigned byte compare).  The upper bits are reproduced exactly (a caller that reads all of EAX sees them).
// A `mov edi,edi` (2 bytes) at 0x00424BEE is alignment filler of the loop head, executed on the fall-through into the loop (the C++ version does not reproduce it).
// Verified in the function lab (tests/lab/FUN_00424be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00424be0(void* /*ecx*/, void* /*edx*/, void* a, void* b) {
    const uint8_t* pb = static_cast<const uint8_t*>(h2::rdp(b, 0));
    const uint8_t* pa = static_cast<const uint8_t*>(h2::rdp(a, 0));
    for (;;) {
        const uint8_t ca = *pa;
        const uint8_t cb = *pb;
        if (ca != cb) return (ca < cb) ? 0xFFFFFF00u : 0u;
        if (ca == 0) return 1u;
        pa += 1;
        pb += 1;
    }
}

} // namespace h2::impl
