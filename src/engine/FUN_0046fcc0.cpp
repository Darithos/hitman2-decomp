// FUN_0046fcc0 -- 0x0046FCC0 -- copy the 16-byte record at this+0x3D (a timer-list entry: callback, two words, a -1 terminator) into the caller's buffer; returns the buffer.
// Called by CallBackIfTime 0x0046FEAD (`lea eax,[esp+0x10] ; mov ecx,esi ; push eax ; call`) and CallBackAndRemove 0x0046FF27, which read the record back through the returned pointer.
//
//   uint32_t __thiscall FUN_0046fcc0(void* this, void* dst);      // RET 4; EAX = dst (`mov eax,[esp+4]`, all of EAX)
//
//   for k in 0..3, in this order: tmp = *(uint32_t*)(this + 0x3D + 4k) ; *(uint32_t*)(dst + 4k) = tmp      // four unaligned dword copies, read-then-write one pair at a time
//   return dst
//
// The copy is four separate read/write pairs in the original's order, so a destination that overlaps the source (dst inside this+0x3D..+0x4C) behaves as in the original.
// Verified in the function lab (tests/lab/FUN_0046fcc0.cpp), including overlapping destinations. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fcc0(void* self, void* /*edx*/, void* dst) {
    const uint8_t* const s = static_cast<const uint8_t*>(self) + 0x3D;
    h2::wr<uint32_t>(dst, 0x0, h2::rd<uint32_t>(s, 0x0));
    h2::wr<uint32_t>(dst, 0x4, h2::rd<uint32_t>(s, 0x4));
    h2::wr<uint32_t>(dst, 0x8, h2::rd<uint32_t>(s, 0x8));
    h2::wr<uint32_t>(dst, 0xC, h2::rd<uint32_t>(s, 0xC));
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst));
}

} // namespace h2::impl
