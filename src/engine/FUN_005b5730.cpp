// FUN_005b5730 -- 0x005B5730 -- iozip.cpp (module guess; census r1225, no Ghidra function; referenced as a table slot of 0x0065F418 / data dword 0x0065F434,
// a vtable-like table: no direct caller): looks an entry up and reads it: 0x005B50E0(name, &info, 0) fills a 0x1C-byte local info record; on success the size
// is n (or, when n == 0, the dword at info+0x12) and 0x005B4E20(&info, buf, 0, size) reads it; returns size, or -1 when either call fails.
//
//   uint32_t __thiscall FUN_005b5730(void* this, uint32_t a1, uint32_t buf, uint32_t n, uint32_t a4);   // RET 0x10; ECX read first (`mov edi,ecx`); a4 unread
//
// 0x005B50E0: thiscall, RET 12, result tested as AL only (bool). 0x005B4E20: thiscall, RET 16, result tested in full. Neither result reaches EAX.
// EAX AT THE RET: size (the chosen n / info+0x12) or 0xFFFFFFFF: all of EAX.
// The local record is 0x1C bytes like the original's frame (R2); the info+0x12 read is an unaligned dword (bytes 0x12..0x15).
// Verified in the function lab (tests/lab/FUN_005b5730.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b5730(void* self, void* /*edx*/, uint32_t a1, uint32_t buf, uint32_t n, uint32_t /*a4*/) {
    uint8_t info[0x1C];
    if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x005B50E0, self, a1, info, 0u)) == 0) return 0xFFFFFFFFu;
    const uint32_t size = (n != 0) ? n : h2::rd<uint32_t>(info, 0x12);
    if (h2::callThis<uint32_t>(0x005B4E20, self, info, buf, 0u, size) == 0) return 0xFFFFFFFFu;
    return size;
}

} // namespace h2::impl
