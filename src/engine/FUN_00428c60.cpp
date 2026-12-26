// FUN_00428c60 -- 0x00428C60 -- geombuffer.cpp: release a block `blk` of the geometry buffer (its size dword at blk+0x5A, a trailer pointer at blk+size-4) and account for it.
//
//   uint32_t __thiscall FUN_00428c60(void* this, void* blk);   // RET 4; ECX read; EAX = the new value of [this+0x38] (`sub eax,ebp ; mov [esi+0x38],eax`)
//
//   --[this+0x3C];
//   size = [blk+0x5A] ; p = blk + size - 4 ;
//   if ([p] != 0) { alloc = [0x006A8C58] ; alloc->vf51([p]) ; [p] = 0 ; }                       // slot 51 (offset 0xCC), one argument
//   size = [blk+0x5A] (re-read) ; n = (size + 0xF) & ~0xF ;
//   0x005B06D0([this+0x2C], blk - [this+0x30], n) ;                                             // __thiscall, RET 8: ecx = [this+0x2C], args (blk - base, n)
//   alloc = [0x006A8C58] (re-read) ; alloc->vf18(blk, n, 0x20A0FF) ;                            // slot 18 (offset 0x48), three arguments
//   return [this+0x38] -= size ;
//
// Global 0x006A8C58 holds an object pointer (read twice: before and after the call, as the original). receiver unknown slot 51 / slot 18 (the object held by 0x006A8C58; wide-list mixed-pop
// sets slot 51 [0,1,2,5], slot 18 [0..7]); mocked with the pushed arities 1 and 3.
// Verified in the function lab (tests/lab/FUN_00428c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428c60(void* self, void* /*edx*/, void* blk) {
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) - 1u);
    const uint32_t size0 = h2::rd<uint32_t>(blk, 0x5A);
    uint8_t* const p = static_cast<uint8_t*>(blk) + size0 - 4u;
    const uint32_t tail = h2::rd<uint32_t>(p, 0);
    if (tail != 0u) {
        void* const a = h2::gp(0x006A8C58);
        h2::vcall<uint32_t>(a, 51, tail);
        h2::wr<uint32_t>(p, 0, 0u);
    }
    const uint32_t size = h2::rd<uint32_t>(blk, 0x5A);
    const uint32_t n = (size + 0xFu) & 0xFFFFFFF0u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x30);
    h2::callThis<uint32_t>(0x005B06D0, h2::rdp(self, 0x2C), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)) - base, n);
    void* const a2 = h2::gp(0x006A8C58);
    h2::vcall<uint32_t>(a2, 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)), n, 0x0020A0FFu);
    const uint32_t r = h2::rd<uint32_t>(self, 0x38) - size;
    h2::wr<uint32_t>(self, 0x38, r);
    return r;
}

} // namespace h2::impl
