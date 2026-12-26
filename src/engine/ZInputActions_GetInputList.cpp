// ZInputActions::GetInputList(index) -- 0x004090C0 (ZInputActions vtable 0x0063B758, slot 29 at 0x0063B7CC) -- the first dword of entry `index` of the 16-byte-entry table at 0x006820C8
// (a pointer to the input-device description), or 0 when `index` is past the end.
//
//   uint32_t __thiscall ZInputActions_GetInputList(ZInputActions* this /* ECX is never read */, uint32_t index);   // RET 4; EAX = the table entry's first dword, or 0
//
// if (table[0].first == 0) return 0;                                  // the table ends at the first entry whose first dword is 0 (the image has 7 entries, then a zero)
// for (i = 0; ; ++i) { if (i == index) return table[i].first;  if (table[i + 1].first == 0) return 0; }     // `cmp eax,edx; jz`, then `mov esi,[ecx+0x10]; add ecx,0x10; inc eax; test esi,esi; jnz`
//
// Global: 0x006820C8 (read, INDEXED: stride 0x10; the address itself is used as the walk pointer and the final read is table[i].first again: a re-read of the same dword).
// EAX is written in full on every path (`xor eax,eax` or the loaded dword). Decided from the asm: __thiscall-shaped, one stack argument, RET 4, ECX is only written; only the vtable references it.
// Verified in the function lab (tests/lab/ZInputActions_GetInputList.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZInputActions_GetInputList(void* /*self*/, void* /*edx*/, uint32_t index) {
    if (h2::g<uint32_t>(0x006820C8) == 0) return 0u;
    uint32_t i = 0;
    for (;;) {
        if (i == index) return h2::g<uint32_t>(0x006820C8 + (i << 4));
        const uint32_t next = h2::g<uint32_t>(0x006820C8 + (i << 4) + 0x10u);
        ++i;
        if (next == 0) return 0u;
    }
}

} // namespace h2::impl
