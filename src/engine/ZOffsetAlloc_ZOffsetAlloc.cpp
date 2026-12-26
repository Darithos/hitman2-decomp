// ZOffsetAlloc_ZOffsetAlloc -- 0x005B0570 -- reftab.cpp: constructor of an offset/length table: reserves room for a3 records of 8 bytes and stores the first record (a1, a2 - a1).
//
//   ZOffsetAlloc* __thiscall ZOffsetAlloc_ZOffsetAlloc(ZOffsetAlloc* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (mov eax,esi)
//
// this[0x0C] = a3;  this[0] = 0x0063B378 (vtable);
// buf = allocator ? allocator.vf1(a3 << 3) : crt_alloc(0x005A0D7B)((a3 << 3) & 0x1FFFFFFF);     // allocator = *(*(0x006643CC)) (the .rdata constant holds the ADDRESS 0x006A8C58): slot 1 = 0x4/4,
//                                                                                               //   one stack argument popped by the callee; 0x005A0D7B is cdecl (`add esp,4`), RET 0
// this[4] = buf;  this[8] = 0;
// if (!(a2 > a1))  { h = *(*(0x006643D4)); /* .rdata constant = ADDRESS 0x006A8C88 of a handler-pointer global */  if (h) h(); else INT3; }      // "a2 <= a1" error handler, no arguments
// n = this[8];  e = this[4] + n*8;  this[8] = n + 1;  e[4] = a2 - a1;  e[0] = a1;                 // (n is 0 unless the handler changed it)
// return this;
// Slot 1 of the allocator object: receiver class unknown (receiver unknown slot 1); the push is popped by the call itself (rule (m) not applied).
// cov_waiver +0x5C int3: reachable only when the handler global 0x006A8C88 is 0 (the null-handler pattern); the INT3 itself is not driven. It is kept (`__debugbreak`) and the code after it is live.
// Verified in the function lab (tests/lab/ZOffsetAlloc_ZOffsetAlloc.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZOffsetAlloc_ZOffsetAlloc(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0, 0x0063B378u);
    const uint32_t size = a3 << 3;
    void* const alloc = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::g<uint32_t>(h2::g<uint32_t>(0x006643CC))));
    uint32_t buf;
    if (alloc != nullptr) buf = h2::vcall<uint32_t>(alloc, 1, size);
    else buf = h2::callCdecl<uint32_t>(0x005A0D7B, size & 0x1FFFFFFFu);
    h2::wr<uint32_t>(self, 4, buf);
    h2::wr<uint32_t>(self, 8, 0u);
    if (!(a2 > a1)) {
        const uint32_t handler = h2::g<uint32_t>(h2::g<uint32_t>(0x006643D4));
        if (handler != 0u) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(handler))();
        else __debugbreak();
    }
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 4) + n * 8u));
    h2::wr<uint32_t>(self, 8, n + 1u);
    h2::wr<uint32_t>(e, 4, a2 - a1);
    h2::wr<uint32_t>(e, 0, a1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
