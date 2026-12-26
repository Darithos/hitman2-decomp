// ZSHAPE vtable slot 128 -- 0x0044F770 -- rebuild the cached segment array at +0x1C from the shape's point array.
//
//   uint32_t __thiscall ZSHAPE_vf128(ZSHAPE* this);          // plain RET; looks void, but EAX is left set: see below
//
// this->0x1C = 0;
// if (this->8->0x68 == 0) return;                           // no point source: nothing to build
// n = *callThis(0x0044F750, this);                          // point count (the callee returns a pointer to it)
// this->0x1C = 0;  if (n == 0) return;
// m = n - 1;                                                // number of segments
// buf = callCdecl(0x004DFA10, m * 0x34);                    // allocation, cdecl, one argument (0 = failure)
// if (buf != 0 && (int)(m - 1) >= 0) do { buf[0x30 + 0x34*k] = -1.0f (0xBF800000) } for k = 0 .. m-1 (m times)
// this->0x1C = buf;                                         // (0 when the allocation failed)
// src = callThis(0x0044F730, this);                         // point array, 0x24 bytes per point
// if (m == 0) return;
// for k = 0 .. m-1: copy 12 dwords from src + 0x24*k to buf + 0x34*k  (interleaved read/write, dword by dword, buf re-read from this->0x1C each pass;
//                   the 12 dwords overlap the next point: the source is read 0x0C bytes past the 0x24 stride)
//
// EAX AT THE RET (the original is `void` but every path leaves a value, callers could read it):
//   this->8->0x68 == 0 : EAX = this->8 (the pointer loaded first);   n == 0 : EAX = 0;   m == 0 : EAX = the 0x0044F730 result;
//   after the copy loop : EAX = src + 0x24 * m  (the running source pointer).
// Verified in the function lab (tests/lab/ZSHAPE_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHAPE_vf128(void* self, void* /*edx*/) {
    const uint32_t src8 = rd<uint32_t>(self, 8);                                   // mov eax,[edi+8]
    wr<uint32_t>(self, 0x1C, 0u);
    if (rd<uint32_t>(rdp(self, 8), 0x68) == 0u) return src8;
    const uint32_t cntp = h2::callThis<uint32_t>(0x0044F750, self);
    const uint32_t n = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cntp)), 0);
    wr<uint32_t>(self, 0x1C, 0u);
    if (n == 0u) return n;
    const uint32_t m = n - 1u;                                                     // ebx
    uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, m * 0x34u);
    if (buf != 0u) {
        if (static_cast<int32_t>(m - 1u) >= 0) {                                   // lea edx,[ebx-1] ; cmp edx,0 ; jl
            uint32_t k = m;
            uint32_t p = buf + 0x30u;
            do {
                wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, 0xBF800000u);
                p += 0x34u;
            } while (--k != 0u);
        }
    }
    wr<uint32_t>(self, 0x1C, buf);
    uint32_t src = h2::callThis<uint32_t>(0x0044F730, self);
    if (m == 0u) return src;
    uint32_t off = 0u;
    uint32_t left = m;
    do {
        const uint32_t dst = rd<uint32_t>(self, 0x1C) + off;
        for (uint32_t d = 0; d < 0x30u; d += 4u)
            wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst + d)), 0,
                         rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(src + d)), 0));
        src += 0x24u;
        off += 0x34u;
    } while (--left != 0u);
    return src;
}

} // namespace h2::impl
