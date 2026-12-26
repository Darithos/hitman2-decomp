// FUN_005b6f40 -- 0x005B6F40 -- iozip.cpp (census r1225, no Ghidra function): function-table entry (refs: table 0x0065F4B8 (stored by code at 0x005B72D1 / 0x005B73AF), slot dword
// 0x0065F520 = entry 26). Seeks the C stream held in *handle: fseek(*handle, offset, origin).
//
//   uint32_t __stdcall FUN_005b6f40(FILE** handle, int32_t offset, int32_t origin);   // RET 0xC; ECX is never read (it is overwritten by `mov ecx,[esp+8]` before any use): stdcall
//
//   return 0x005A1BBC(*handle, offset, origin);      // 0x005A1BBC = the CRT's fseek (cdecl: the caller's `add esp,0xC`); EAX = its result (0 / -1, written on every path)
//
// Declared __fastcall with the two unread register placeholders (rule (n)); same three stack arguments, RET 0xC. Size 28 (0x005B6F40..0x005B6F5B; capstone over the exe bytes,
// NOP filler follows the RET 0xC). Verified in the function lab (tests/lab/FUN_005b6f40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6f40(void* /*ecx*/, void* /*edx*/, void* handle, uint32_t offset, uint32_t origin) {
    return h2::callCdecl<uint32_t>(0x005A1BBC, h2::rd<uint32_t>(handle, 0), offset, origin);
}

} // namespace h2::impl
