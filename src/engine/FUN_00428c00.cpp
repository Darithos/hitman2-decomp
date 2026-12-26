// FUN_00428c00 -- 0x00428C00 -- geombuffer.cpp: reserve an element of (n + 0x13) & ~0xF bytes in a pool: bump the element counter and the used size, get a slot offset from the allocator
// object [this+0x2C] (0x005B07F0), colour the new block through the global render/debug object [0x006A8C58] (virtual slot 18) and initialise its header and trailer.
//
//   void* __thiscall FUN_00428c00(void* this, uint32_t n);   // RET 4; EAX = the block address (`mov eax,esi`, all 32 bits)
//
//   [this+0x3C] += 1;  size = (n + 0x13) & ~0xF;  [this+0x38] += size;       // counter and used size (old values read before the stores)
//   blk = [this+0x30] + 0x005B07F0([this+0x2C], (size + 0xF) & ~0xF, 1);     // __thiscall (ECX = [this+0x2C]), RET 8 (pushed 1 then the rounded size); full EAX; [this+0x30] read AFTER the call
//   g = [0x006A8C58];  g->vf18(blk, (size + 0xF) & ~0xF, 0x0040C0FF);         // call [[g]+0x48]: THREE stack arguments (pushed 0x40C0FF, rounded size, blk); result unused
//   [blk+0x5A] = size;  [blk + size - 4] = 0;
//   return blk;
//
// Virtual call: slot 18 of the object in the global 0x006A8C58 (receiver class not visible: receiver unknown slot 18, 3 stack arguments, balanced by the original itself); its result is
// not used (EAX = ESI after it), so a plain vcall is exact. Global: 0x006A8C58 (read, object pointer). Verified in the function lab (tests/lab/FUN_00428c00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_00428c00(void* self, void* /*edx*/, uint32_t n) {
    const uint32_t count = h2::rd<uint32_t>(self, 0x3C);
    const uint32_t used = h2::rd<uint32_t>(self, 0x38);
    void* const alloc = h2::rdp(self, 0x2C);
    h2::wr<uint32_t>(self, 0x3C, count + 1u);
    const uint32_t size = (n + 0x13u) & 0xFFFFFFF0u;
    const uint32_t rounded = (size + 0xFu) & 0xFFFFFFF0u;
    h2::wr<uint32_t>(self, 0x38, used + size);
    const uint32_t off = h2::callThis<uint32_t>(0x005B07F0, alloc, rounded, 1u);
    uint8_t* const blk = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x30) + off));
    h2::vcall<uint32_t>(h2::gp(0x006A8C58), 18, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk)), rounded, 0x0040C0FFu);
    h2::wr<uint32_t>(blk, 0x5A, size);
    h2::wr<uint32_t>(blk, static_cast<uintptr_t>(size - 4u), 0u);
    return blk;
}

} // namespace h2::impl
