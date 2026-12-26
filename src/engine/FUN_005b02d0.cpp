// FUN_005b02d0 -- 0x005B02D0 -- vtable slot 43 (0x0065F26C, data reference only) of the class with vtable 0x0065F1C0: copy `count` dwords from `src` to the buffer pointer at this+4 (`rep movsd`).
//
//   void* __thiscall FUN_005b02d0(void* this, const uint32_t* src, uint32_t count);       // RET 8; EAX = this (`mov eax,ecx` before the copy; nothing writes EAX afterwards), all of EAX
//
//   dst = [this+4] ;                                                  // read BEFORE the copy
//   for (i = 0; i < count; ++i) dst[i] = src[i] ;                     // `rep movsd`, direction flag clear (forward), one dword at a time: an overlapping source/destination behaves like the original
//
// Verified in the function lab (tests/lab/FUN_005b02d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005b02d0(void* self, void* /*edx*/, const void* src, uint32_t count) {
    uint8_t* dst = static_cast<uint8_t*>(h2::rdp(self, 4));
    const uint8_t* s = static_cast<const uint8_t*>(src);
    while (count != 0u) {
        h2::wr<uint32_t>(dst, 0, h2::rd<uint32_t>(s, 0));
        dst += 4;
        s += 4;
        --count;
    }
    return self;
}

} // namespace h2::impl
