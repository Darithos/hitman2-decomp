// FUN_005789a0 -- 0x005789A0 -- tracklnk_hm2_if.cpp: push_back of one dword into a vector of dwords {begin, end, capacity_end} (the STL vector<T*> insert-at-end with reallocation). Called from
// 0x0057463B.
//
//   uint32_t __thiscall FUN_005789a0(vector* this, const uint32_t* val);     // RET 4; EAX = the new end (room left) or the new capacity end (after a reallocation)
//
//   if (end != cap) { if (end) *end = *val; return this->end += 4; }      // `end` re-read for the increment
//   n = (end - begin) >> 2 (signed);  n = n ? 2 * n : 1;                 // 2 * n == 0 is impossible here (|n| < 2^29): the `new = 0` block is dead
//   nb = 0x005C9380(n * 4);                                              // allocator, __stdcall-like (RET 4, ECX loaded with this but never read)
//   d = nb; for (s = this->begin; s != end; ++s, ++d) 0x0050D130(d, s);  // copy-construct: register convention ECX = dst, EDX = src
//   if (d) *d = *val;  d2 = d + 1;
//   cur = this->end;  for (s = end; s != cur; ++s, ++d2) 0x0050D130(d2, s);   // the original computes s = (d2 - d) + end - 4 = end
//   if ((cap - begin) >> 2) 0x005C93B0(this->begin, ((cap - begin) >> 2) * 4);   // deallocate (RET 8, ECX loaded but never read)
//   this->begin = nb;  this->end = d2;  this->cap = nb + n * 4;  return nb + n * 4;
//
// C++ with the copy-construct helper 0x0050D130 called through a __fastcall pointer (it takes ECX AND EDX as inputs and returns nothing the function uses). 0x005C9380 / 0x005C93B0 read no
// ECX (both overwrite it first: `mov ecx,[eax]`), so they are called as __stdcall. The original writes its own argument slot ([esp+0x20] <- d2, RET 4: callee pops, not observable).
// pad 0x00578A4E (2 bytes `mov edi,edi`, executed) not reproduced. cov_waiver +0x48..+0x4F (0x005789E8 `mov [esp+0x10],eax ; jmp`): unreachable, 2 * n with n = sar(end - begin, 2) != 0 is
// never 0 (|n| < 2^29). Verified in tests/lab/FUN_005789a0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005789a0(void* self, void* /*edx*/, const uint32_t* val) {
    using h2::rd;
    using h2::wr;
    typedef void(__fastcall * CopyFn)(uint32_t, uint32_t);
    const uint32_t end = rd<uint32_t>(self, 4);
    if (end != rd<uint32_t>(self, 8)) {
        if (end) *reinterpret_cast<uint32_t*>(end) = *val;
        const uint32_t ne = rd<uint32_t>(self, 4) + 4;
        wr<uint32_t>(self, 4, ne);
        return ne;
    }
    int32_t n = static_cast<int32_t>(end - rd<uint32_t>(self, 0)) >> 2;
    uint32_t nb;
    if (n == 0) {
        n = 1;
        nb = h2::callStd<uint32_t>(0x005C9380, static_cast<uint32_t>(n) * 4u);
    } else {
        n = static_cast<int32_t>(static_cast<uint32_t>(n) * 2u);
        nb = (n == 0) ? 0u : h2::callStd<uint32_t>(0x005C9380, static_cast<uint32_t>(n) * 4u);
    }
    uint32_t d = nb;
    for (uint32_t s = rd<uint32_t>(self, 0); s != end; s += 4, d += 4)
        reinterpret_cast<CopyFn>(h2::resolveCall(0x0050D130))(d, s);
    if (d) *reinterpret_cast<uint32_t*>(d) = *val;
    const uint32_t cur = rd<uint32_t>(self, 4);
    uint32_t d2 = d + 4;
    if (end != cur) {
        uint32_t s = end;
        do {
            reinterpret_cast<CopyFn>(h2::resolveCall(0x0050D130))(d2, s);
            d2 += 4;
            s += 4;
        } while (s != cur);
    }
    const uint32_t ob = rd<uint32_t>(self, 0);
    const int32_t oc = static_cast<int32_t>(rd<uint32_t>(self, 8) - ob) >> 2;
    if (oc != 0) h2::callStd<void>(0x005C93B0, ob, static_cast<uint32_t>(oc) * 4u);
    const uint32_t ncap = nb + static_cast<uint32_t>(n) * 4u;
    wr<uint32_t>(self, 0, nb);
    wr<uint32_t>(self, 4, d2);
    wr<uint32_t>(self, 8, ncap);
    return ncap;
}

} // namespace h2::impl
