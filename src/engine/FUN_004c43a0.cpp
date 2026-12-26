// FUN_004c43a0 -- 0x004C43A0 -- (zwindowspack.cpp) a qsort / bsearch comparator: the difference of the first dwords of two records.
// Referenced as a pushed function pointer: `push 0x004C43A0` at 0x004C3C3D / 0x004C3C9D / 0x004C3D18 and 0x004C43D3 (the last one before
// `push 8 ; push ebp ; push edi ; call 0x005A23B4 ; add esp,0x10`, the CRT qsort: the comparator is called __cdecl). ECX / EDX never read, plain RET:
//
//   int __cdecl FUN_004c43a0(const uint32_t* a, const uint32_t* b);
//
//   mov eax,[esp+4] ; mov ecx,[esp+8] ; mov eax,[eax] ; sub eax,[ecx] ; ret        EAX = *a - *b (32-bit wrap)
//
// ECX is left holding b (a scratch register for a cdecl caller). Verified in tests/lab/FUN_004c43a0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __cdecl FUN_004c43a0(const void* a, const void* b) {
    const uint32_t x = h2::rd<uint32_t>(a, 0);
    return x - h2::rd<uint32_t>(b, 0);
}

} // namespace h2::impl
