// ZLINEOBJ vtable slot 149 -- 0x004C0810 -- replace the name string at this+0x128 with a freshly allocated copy of `str`, then call this->vf153().
//
//   uint32_t __thiscall ZLINEOBJ_vf149(ZLINEOBJ* this, const char* str);   // RET 4; EAX = the result of the slot 153 call (ZLINEOBJ_vf153 0x004C0890: plain RET, deterministic, never the entry EAX per the audit)
//
//   old = *(this+0x128);  if (old) callCdecl(0x004029D0, old);                   // free (cdecl: the caller pops)
//   len = strlen(str) + 1;                                                        // repne scasb
//   p = callCdecl(0x004DFA10, len);  *(this+0x128) = p;                           // alloc (cdecl)
//   byte loop: do { c = *str++; *p++ = c; } while (c);                            // copies the NUL too; forward byte by byte (overlap smears like the original)
//   return vcall(this, 153);                                                      // vtable re-read from this
// Verified in the function lab (tests/lab/ZLINEOBJ_vf149.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf149(void* self, void* /*edx*/, const char* str) {
    const uint32_t old = h2::rd<uint32_t>(self, 0x128);
    if (old != 0) h2::callCdecl<uint32_t>(0x004029D0, old);
    uint32_t ecx = 0xFFFFFFFFu;                                            // repne scasb
    {
        const volatile uint8_t* q = reinterpret_cast<const volatile uint8_t*>(str);
        for (;;) {
            const uint8_t b = *q++;
            --ecx;
            if (b == 0) break;
        }
    }
    const uint32_t len = ~ecx;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, len);
    h2::wr<uint32_t>(self, 0x128, p);
    const volatile uint8_t* s = reinterpret_cast<const volatile uint8_t*>(str);
    volatile uint8_t* d = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(p));
    uint8_t c;
    do {
        c = *s;
        ++s;
        *d = c;
        ++d;
    } while (c != 0);
    return h2::vcall<uint32_t>(self, 153);
}

} // namespace h2::impl
