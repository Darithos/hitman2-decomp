// FUN_00409610 -- 0x00409610 -- allocate a slot of the 512-entry action table of the input-action system: return the address of the first free 9-byte entry.
//
//   uint32_t __thiscall FUN_00409610(void* this);                 // plain RET, no stack argument; EAX = the address of the free entry (this + 0x10 + 9*i), 0 when none is free
//
//   if ([this+0x1210] == 0x200) {                                  // the table is full: call the handler stored in the global 0x006A8C88 (the null-handler pattern)
//       h = [0x006A8C88] ; if (h == 0) INT3 ; else h(this) ;       // `call eax` with ECX = this, no stack argument; the result is not used (EAX is zeroed right after)
//   }
//   for (i = 0; i < 0x200; ++i) {                                  // entries of 9 bytes starting at this+0x10; an entry is free when its dword at +0 and its dword at +5 are both 0
//       e = this + 0x10 + 9*i ;
//       if ([e] == 0 && [e+5] == 0) { ++[this+0x1210] ; return e ; }
//   }
//   return 0 ;
//
// The INT3 (null handler) is the byte at 0x0040962C inside the size (76 bytes, ends with the RET at 0x0040965B); execution continues at 0x0040962D after it (the lab's vectored handler
// resumes there). Global read: 0x006A8C88 (declared in the lab test). The handler call's result is never returned (EAX = 0 follows), so no callee-EAX preload is needed.
// Verified in the function lab (tests/lab/FUN_00409610.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409610(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x1210) == 0x200u) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h) h2::callThis<uint32_t>(h, self);
        else __debugbreak();
    }
    uint8_t* e = static_cast<uint8_t*>(self) + 0x10;
    for (uint32_t i = 0; i < 0x200u; ++i, e += 9) {
        if (h2::rd<uint32_t>(e, 0) == 0u && h2::rd<uint32_t>(e, 5) == 0u) {
            h2::wr<uint32_t>(self, 0x1210, h2::rd<uint32_t>(self, 0x1210) + 1u);
            return (uint32_t)(uintptr_t)e;
        }
    }
    return 0u;
}

} // namespace h2::impl
