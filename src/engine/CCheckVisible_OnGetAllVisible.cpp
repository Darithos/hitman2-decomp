// CCheckVisible_OnGetAllVisible -- 0x0048E470 -- CCheckVisible::OnGetAllVisible(void* key) (checkvisible.cpp): for the seer registered under `key`, refresh the visibility record of every object it
// currently sees.
//
//   uint32_t __thiscall CCheckVisible_OnGetAllVisible(void* this, uint32_t key);       // RET 4; EAX = 0 (seer not found) or 1, both full writes (`xor eax,eax` / `mov eax,1`)
//
//   if (!(0x0048E760(this, &idx, key) & 0xFF)) return 0;               // GetSeer: __thiscall, 2 stack args (out pointer, key), RET 8; ONLY AL is tested (`test al,al`)
//   p = this + idx * 0x1B0 + 0x6DE;                                    // the seer's row of 200 status words (`lea eax,[edx+ebx+0x6be] ; lea edi,[eax+0x20]`)
//   for (k = 0; k < 200; ++k, p += 2) {                                // unsigned `jc` loop
//       w = (uint16)*p;
//       if ((w & 0x8000) && (w & 0x4000)) 0x0048EC30(this, idx, k, 1, 1);          // UpdateVisible: __thiscall, 4 stack args (RET 0x10); idx re-read from the stack slot at every call
//   }
//   return 1;
//
// `idx` is the function's own STACK ARGUMENT SLOT (`lea ecx,[esp+0xc]` after `push ebx ; push eax` = the address of the key argument), overwritten by GetSeer with the seer's index; our version uses a
// 4-byte local initialised with the key (the callee writes one dword). Row start is computed once before the loop from the index; idx itself is re-read from the slot only for the call arguments.
// Differs from CCheckVisible_OnSendVisiblePing by the swapped index/counter roles and the row stride (0x1B0 bytes = 0xD8 words, the original's `imul edx,edx,0x1b0`).
// No global, no virtual call, x87: none. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/CCheckVisible_OnGetAllVisible.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnGetAllVisible(void* self, void* /*edx*/, uint32_t key) {
    volatile uint32_t idx = key;
    const uint32_t found = h2::callThis<uint32_t>(0x0048E760, self, const_cast<uint32_t*>(&idx), key);
    if ((found & 0xFFu) == 0u) return 0u;
    const uint32_t row = 0x6DEu + idx * 0x1B0u;
    for (uint32_t k = 0; k < 200u; ++k) {
        const uint32_t w = h2::rd<uint16_t>(self, row + k * 2u);
        if (((w >> 15) & 1u) != 0u && ((w >> 14) & 1u) != 0u) {
            h2::callThis<uint32_t>(0x0048EC30, self, static_cast<uint32_t>(idx), k, 1u, 1u);
        }
    }
    return 1u;
}

} // namespace h2::impl
