// FUN_005df630 -- 0x005DF630 -- hostinterface.cpp: assign the C string held at [this+0xC] to a byte-string object `str` {+0 begin, +4 end (points at the NUL), +8 capacity end};
// returns AL = 1 (true) over a computed value in bits 8..31.
//
//   uint32_t __thiscall FUN_005df630(void* this, String* str);   // RET 4; ECX = this (read first: `mov edx,[ecx+0xC]`)
//
//   s = [this+0xC]; len = strlen(s) (repne scasb); send = s + len; size = end - begin;
//   if (len <= size) { rep movs len bytes s -> begin; ne = [str] + len; oe = [str+4];
//                      if (ne == oe) return (len & ~0xFF) | 1;
//                      0x005A1EF0(ne, oe, 1) (memmove of the NUL, __cdecl); [str+4] += ne - oe; return ([str+4] & ~0xFF) | 1; }
//   rep movs size bytes s -> begin; sz = [str+4] - [str]; p = s + sz; if (p == send) return (sz & ~0xFF) | 1;
//   rem = send - p;
//   if (sz + rem <= [str+8] - [str] - 1) {                     // room: append in place
//       0x005A1EF0([str+4] + 1, p + 1, send - (p + 1)); ((char*)[str+4])[rem] = 0; *(char*)[str+4] = *p; [str+4] += rem; return ([str+4] & ~0xFF) | 1; }
//   newcap = max(sz, rem) + sz + 1; nb = 0x005D6320(newcap) (allocation, RET 4, ECX = str);
//   d = 0x005D67F0(ecx = [str], edx = [str+4], nb) (copy of the old bytes: TRUE register inputs ECX / EDX + 1 stack arg, RET 4, returns the end);
//   0x005A1EF0(d, p, rem); d += rem; *d = 0;
//   if ([str]) 0x005D6340([str], [str+8] - [str]) (free, RET 8, ECX = str);
//   [str+4] = d; [str] = nb; [str+8] = nb + newcap; return ((nb + newcap) & ~0xFF) | 1;
//
// EAX: the original ends every path in `mov al,1` over the last value it had in EAX (shown above per path); reproduced in full. Written as C++ (the same algorithm as the verified
// FUN_005e5ae0, an inlined std::string::assign(const char*)). The two `rep movsd ; rep movsb` copies use __movsd / __movsb (same forward order, so an overlapping source behaves as in
// the original); `repne scasb` is a strlen loop. 0x005D67F0 reads ECX and EDX as inputs: called as __fastcall through h2::resolveCall (the original reads no EDX after that call).
// 0x005A1EF0 is a plain-RET __cdecl (`add esp,0xC`). The original keeps rem / nb in its own argument slot (writes own arg slot, RET 4 thiscall); locals here.
// Verified in the function lab (tests/lab/FUN_005df630.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005df630(void* self, void* /*edx*/, void* str) {
    typedef uint32_t(__fastcall * CopyFn)(uint32_t, uint32_t, uint32_t);
    auto P = [](uint32_t v) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v)); };
    auto movs = [](uint32_t dst, uint32_t src, uint32_t n) {
        __movsd(reinterpret_cast<unsigned long*>(static_cast<uintptr_t>(dst)), reinterpret_cast<const unsigned long*>(static_cast<uintptr_t>(src)), n >> 2);
        __movsb(reinterpret_cast<unsigned char*>(static_cast<uintptr_t>(dst + (n & ~3u))), reinterpret_cast<const unsigned char*>(static_cast<uintptr_t>(src + (n & ~3u))), n & 3u);
    };
    auto al1 = [](uint32_t v) { return (v & 0xFFFFFF00u) | 1u; };
    const uint32_t src = h2::rd<uint32_t>(self, 0xC);
    const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(src));
    uint32_t len = 0;
    while (s[len] != 0) ++len;
    const uint32_t send = src + len;
    const uint32_t begin = h2::rd<uint32_t>(str, 0);
    const uint32_t size = h2::rd<uint32_t>(str, 4) - begin;
    if (len <= size) {
        movs(begin, src, len);
        const uint32_t ne = h2::rd<uint32_t>(str, 0) + len;
        const uint32_t oe = h2::rd<uint32_t>(str, 4);
        if (ne == oe) return al1(len);
        h2::callCdecl<void>(0x005A1EF0, ne, oe, 1u);
        const uint32_t e = h2::rd<uint32_t>(str, 4) + (ne - oe);
        h2::wr<uint32_t>(str, 4, e);
        return al1(e);
    }
    movs(begin, src, size);
    const uint32_t e = h2::rd<uint32_t>(str, 4);
    const uint32_t b = h2::rd<uint32_t>(str, 0);
    const uint32_t sz = e - b;
    const uint32_t p = sz + src;
    if (p == send) return al1(sz);
    const uint32_t room = h2::rd<uint32_t>(str, 8) - b - 1;
    const uint32_t rem = send - p;
    if (rem + sz <= room) {
        const uint32_t p1 = p + 1;
        h2::callCdecl<void>(0x005A1EF0, h2::rd<uint32_t>(str, 4) + 1, p1, send - p1);
        P(h2::rd<uint32_t>(str, 4))[rem] = 0;
        *P(h2::rd<uint32_t>(str, 4)) = *P(p);
        const uint32_t ne = h2::rd<uint32_t>(str, 4) + rem;
        h2::wr<uint32_t>(str, 4, ne);
        return al1(ne);
    }
    const uint32_t m = (sz < rem) ? rem : sz;
    const uint32_t newcap = m + sz + 1;
    const uint32_t nb = h2::callThis<uint32_t>(0x005D6320, str, newcap);
    const uint32_t oend = h2::rd<uint32_t>(str, 4);
    const uint32_t obeg = h2::rd<uint32_t>(str, 0);
    uint32_t d = reinterpret_cast<CopyFn>(h2::resolveCall(0x005D67F0))(obeg, oend, nb);
    h2::callCdecl<void>(0x005A1EF0, d, p, rem);
    d += send - p;
    *P(d) = 0;
    const uint32_t ob = h2::rd<uint32_t>(str, 0);
    if (ob != 0) h2::callThis<void>(0x005D6340, str, ob, h2::rd<uint32_t>(str, 8) - ob);
    h2::wr<uint32_t>(str, 4, d);
    h2::wr<uint32_t>(str, 0, nb);
    h2::wr<uint32_t>(str, 8, nb + newcap);
    return al1(nb + newcap);
}

} // namespace h2::impl
