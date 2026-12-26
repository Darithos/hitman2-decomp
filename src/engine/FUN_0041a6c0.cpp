// FUN_0041a6c0 -- 0x0041A6C0 -- sysmemps2new.cpp: linear search of an array of object pointers for the first one that accepts `arg`.
//
//   uint32_t __thiscall FUN_0041a6c0(void* this, uint32_t arg);   // RET 4; EAX = 0 when none accepts (xor eax,eax), else index+1 (lea eax,[esi+1]) in full
//
//   n = [this+0x45];  for (i = 0; n != 0 && i != n; ) { o = [this+0x35+4*i]; if (o && (o.0x005B9410(arg) & 0xFF)) return i+1; n = [this+0x45] (re-read); ++i; }
//   return 0;
//
// 0x005B9410: thiscall (ECX = the element), one stack arg (RET 4), result tested in AL only. The count is re-read each iteration (the callee may change it); the loop ends on `!=` (unsigned).
// Verified in the function lab (tests/lab/FUN_0041a6c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a6c0(void* self, void* /*edx*/, uint32_t arg) {
    uint32_t n = h2::rd<uint32_t>(self, 0x45);
    if (n == 0u) return 0u;
    uint32_t i = 0;
    do {
        void* const o = h2::rdp(self, 0x35u + 4u * i);
        if (o != nullptr) {
            if ((h2::callThis<uint32_t>(0x005B9410, o, arg) & 0xFFu) != 0u) return i + 1u;
        }
        n = h2::rd<uint32_t>(self, 0x45);
        ++i;
    } while (i != n);
    return 0u;
}

} // namespace h2::impl
