// FUN_004bb320 -- 0x004BB320 -- "is not whitespace": 0 when the argument is 0x0A, 0x0D, 0x20 or 0x09, else 1.
//
//   uint32_t __stdcall FUN_004bb320(uint32_t c);                    // RET 4, ECX not read; EAX = 0 or 1 (`mov eax,1` / `xor eax,eax`, all of EAX); the compares are on the full 32-bit argument
//
// Verified in the function lab (tests/lab/FUN_004bb320.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_004bb320(void* /*ecx*/, void* /*edx*/, uint32_t c) {
    if (c == 0x0Au || c == 0x0Du || c == 0x20u || c == 0x09u) return 0u;
    return 1u;
}

} // namespace h2::impl
