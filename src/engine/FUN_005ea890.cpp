// FUN_005ea890 -- 0x005EA890 -- runtime_signature.cpp: assign another byte-string object to this one (operator=); strings are {+0 begin, +4 end (points at the
// terminating NUL), +8 capacity end}; returns this.
//
//   String* __thiscall FUN_005ea890(String* this, const String* other);   // RET 4; ECX = this; EAX = this on every return
//
//   if (other == this) return this; send = other[4]; s = other[0]; len = send - s; size = end - begin;
//   if (len <= size) { rep movs len bytes s -> begin; ne = [this] + len; oe = [this+4];
//                      if (ne != oe) { 0x005A1EF0(ne, oe, 1) (memmove of the NUL, __cdecl); [this+4] = [this+4] + (ne - oe); } return this; }
//   rep movs size bytes s -> begin; sz = [this+4] - [this]; p = s + sz; if (p == send) return this;
//   rem = send - p;
//   if (sz + rem <= [this+8] - [this] - 1) {                     // room: append in place
//       0x005A1EF0([this+4] + 1, p + 1, send - (p + 1)); ((char*)[this+4])[rem] = 0; *(char*)[this+4] = *p; [this+4] += rem; return this; }
//   newcap = max(sz, rem) + sz + 1; nb = 0x005D6320(newcap) (allocation, RET 4, ECX = this);
//   d = 0x005D67F0(ecx = [this], edx = [this+4], nb) (copy the old bytes, TRUE register inputs ECX/EDX + 1 stack arg, RET 4, returns the end);
//   0x005A1EF0(d, p, rem); d += rem; *d = 0;
//   if ([this]) 0x005D6340([this], [this+8] - [this]) (free, RET 8, ECX = this);
//   [this+4] = d; [this] = nb; [this+8] = nb + newcap; return this;
//
// Written as C++. The two `rep movsd ; rep movsb` copies use the __movsd / __movsb intrinsics (same forward order, so an overlapping source behaves as in the
// original). 0x005D67F0 reads ECX and EDX as inputs: called as __fastcall through h2::resolveCall (the original never reads EDX
// after a call). 0x005A1EF0 is a plain-RET __cdecl (`add esp,0xC`). The first branch's memmove count is the original's `mov eax,edi ; sub eax,edi ; inc eax` = 1.
// The original keeps newcap and nb in its frame (nb in its own argument slot: writes own arg slot, RET 4); locals here.
// Same body as FUN_005e5ae0 (assign from a C string) after the self-check and the range load.
// Verified in the function lab (tests/lab/FUN_005ea890.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ea890(void* self, void* /*edx*/, void* other) {
    typedef uint32_t(__fastcall * CopyFn)(uint32_t, uint32_t, uint32_t);
    auto P = [](uint32_t v) { return reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(v)); };
    auto movs = [](uint32_t dst, uint32_t src, uint32_t n) {
        __movsd(reinterpret_cast<unsigned long*>(static_cast<uintptr_t>(dst)), reinterpret_cast<const unsigned long*>(static_cast<uintptr_t>(src)), n >> 2);
        __movsb(reinterpret_cast<unsigned char*>(static_cast<uintptr_t>(dst + (n & ~3u))), reinterpret_cast<const unsigned char*>(static_cast<uintptr_t>(src + (n & ~3u))), n & 3u);
    };
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    if (other == self) return me;
    const uint32_t send = h2::rd<uint32_t>(other, 4);
    const uint32_t src = h2::rd<uint32_t>(other, 0);
    const uint32_t begin = h2::rd<uint32_t>(self, 0);
    const uint32_t size = h2::rd<uint32_t>(self, 4) - begin;
    const uint32_t len = send - src;
    if (len <= size) {
        movs(begin, src, len);
        const uint32_t ne = h2::rd<uint32_t>(self, 0) + len;
        const uint32_t oe = h2::rd<uint32_t>(self, 4);
        if (ne != oe) {
            h2::callCdecl<void>(0x005A1EF0, ne, oe, 1u);
            h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + (ne - oe));
        }
        return me;
    }
    movs(begin, src, size);
    const uint32_t e = h2::rd<uint32_t>(self, 4);
    const uint32_t b = h2::rd<uint32_t>(self, 0);
    const uint32_t sz = e - b;
    const uint32_t p = sz + src;
    if (p == send) return me;
    const uint32_t room = h2::rd<uint32_t>(self, 8) - b - 1;
    const uint32_t rem = send - p;
    if (rem + sz <= room) {
        const uint32_t p1 = p + 1;
        h2::callCdecl<void>(0x005A1EF0, h2::rd<uint32_t>(self, 4) + 1, p1, send - p1);
        P(h2::rd<uint32_t>(self, 4))[rem] = 0;
        *P(h2::rd<uint32_t>(self, 4)) = *P(p);
        h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(self, 4) + rem);
        return me;
    }
    const uint32_t m = (sz < rem) ? rem : sz;
    const uint32_t newcap = m + sz + 1;
    const uint32_t nb = h2::callThis<uint32_t>(0x005D6320, self, newcap);
    const uint32_t oend = h2::rd<uint32_t>(self, 4);
    const uint32_t obeg = h2::rd<uint32_t>(self, 0);
    uint32_t d = reinterpret_cast<CopyFn>(h2::resolveCall(0x005D67F0))(obeg, oend, nb);
    h2::callCdecl<void>(0x005A1EF0, d, p, rem);
    d += send - p;
    *P(d) = 0;
    const uint32_t ob = h2::rd<uint32_t>(self, 0);
    if (ob != 0) h2::callThis<void>(0x005D6340, self, ob, h2::rd<uint32_t>(self, 8) - ob);
    h2::wr<uint32_t>(self, 4, d);
    h2::wr<uint32_t>(self, 0, nb);
    h2::wr<uint32_t>(self, 8, nb + newcap);
    return me;
}

} // namespace h2::impl
