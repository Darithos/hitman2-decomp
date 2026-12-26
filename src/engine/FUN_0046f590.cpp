// FUN_0046f590 -- 0x0046F590 -- zconditionlist.cpp: append the byte range [first, last) to a counted char buffer (an STL-style string: three dword fields b0 = begin, b1 = end (the terminator
// position), b2 = capacity end). __thiscall, TWO stack arguments (RET 8): a1 = first, a2 = last (char pointers). EAX = this on EVERY path.
//   if (first == last) return this;
//   size = b1 - b0;  n = last - first;  cap = b2 - b0 - 1 (unsigned);
//   if (n + size <= cap)  {   // fits (unsigned JBE)
//       0x005A1EF0(b1 + 1, first + 1, n - 1);  (the CRT memmove, cdecl, 3 stack dwords)   b1[n] = 0;   b1[0] = first[0];   b1 += n;      // the fields / *first are RE-READ after the call as the original does
//   } else {                  // grow
//       newcap = max(size, n) + size + 1 (unsigned compare: size < n -> n);   buf = newcap ? 0x005C9380(this, newcap) (thiscall RET 4, the allocator) : 0;
//       copy the old [b0, b1) (signed length > 0, byte loop) to buf; 0x005A1EF0(buf + oldsize, first, n);   end = buf + oldsize - first + last;  *end = 0;
//       if (b0 != 0 && (b2 - b0) != 0) 0x005C93B0(this, b0, b2 - b0) (thiscall RET 8, the free);   b0 = buf;  b1 = end;  b2 = buf + newcap;
//   }
//
//   uint32_t __thiscall FUN_0046f590(void* this, const uint8_t* first, const uint8_t* last);    // RET 8
//   EAX = this on every path (`mov eax,esi` at both exits). The original writes its own argument slot a1 (`mov [esp+0x18],ebx` / the new buffer): unobservable with RET 8 (the callee pops the slots); the C++ keeps locals.
//
// C++ (no naked body): all control flow is integer, the callees are direct calls through h2::callThis / callCdecl: 0x005C9380 and 0x005C93B0 read no ECX of their own (they load the allocator object [0x006643CC]) and are called with
// ECX = this like the original; 0x005A1EF0 (CRT memmove) is a plain cdecl function. EDX live: none. The newcap == 0 wrap (max + size + 1 == 2^32) is not driven: after it the original stores a byte at
// 0xFFFFFFFF (see cov_waiver in the report).
// Verified in the function lab (tests/lab/FUN_0046f590.cpp) at FNLAB_PC=24 / 53. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046f590(void* self, void* /*edx*/, const uint8_t* first, const uint8_t* last) {
    const uint32_t thisAddr = (uint32_t)(uintptr_t)self;
    if (first == last) return thisAddr;
    const uint32_t b0 = h2::rd<uint32_t>(self, 0);
    const uint32_t b1 = h2::rd<uint32_t>(self, 4);
    const uint32_t b2 = h2::rd<uint32_t>(self, 8);
    const uint32_t size = b1 - b0;
    const uint32_t n = (uint32_t)(uintptr_t)last - (uint32_t)(uintptr_t)first;
    const uint32_t cap = b2 - b0 - 1u;
    if (n + size <= cap) {
        h2::callCdecl<uint32_t>(0x005A1EF0, h2::rd<uint32_t>(self, 4) + 1u, (uint32_t)(uintptr_t)first + 1u, n - 1u);
        *(uint8_t*)(uintptr_t)(n + h2::rd<uint32_t>(self, 4)) = 0;
        const uint8_t c0 = *first;
        *(uint8_t*)(uintptr_t)h2::rd<uint32_t>(self, 4) = c0;
        h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + n);
        return thisAddr;
    }
    const uint32_t mx = (size < n) ? n : size;
    const uint32_t newcap = mx + size + 1u;
    uint32_t buf = 0;
    if (newcap != 0) buf = h2::callThis<uint32_t>(0x005C9380, self, newcap);
    const uint8_t* src = (const uint8_t*)(uintptr_t)h2::rd<uint32_t>(self, 0);
    uint8_t* dst = (uint8_t*)(uintptr_t)buf;
    int32_t len = (int32_t)(h2::rd<uint32_t>(self, 4) - (uint32_t)(uintptr_t)src);
    if (len > 0) {
        do {
            *dst++ = *src++;
            --len;
        } while (len != 0);
    }
    h2::callCdecl<uint32_t>(0x005A1EF0, (uint32_t)(uintptr_t)dst, (uint32_t)(uintptr_t)first, n);
    uint32_t end = ((uint32_t)(uintptr_t)dst - (uint32_t)(uintptr_t)first) + (uint32_t)(uintptr_t)last;
    *(uint8_t*)(uintptr_t)end = 0;
    const uint32_t ob0 = h2::rd<uint32_t>(self, 0);
    const uint32_t obytes = h2::rd<uint32_t>(self, 8) - ob0;
    if (ob0 != 0 && obytes != 0) h2::callThis<uint32_t>(0x005C93B0, self, ob0, obytes);
    h2::wr<uint32_t>(self, 0, buf);
    h2::wr<uint32_t>(self, 4, end);
    h2::wr<uint32_t>(self, 8, buf + newcap);
    return thisAddr;
}

} // namespace h2::impl
