// CCheckVisible_OnSendVisiblePing -- 0x0048E580 -- CCheckVisible::OnSendVisiblePing(void* key) (checkvisible.cpp): for the object registered under `key`, refresh the visibility record of every seer that
// currently sees it.
//
//   uint32_t __thiscall CCheckVisible_OnSendVisiblePing(void* this, uint32_t key);     // RET 4; EAX = 0 (object not found) or 1, both full writes (`xor eax,eax` / `mov eax,1`)
//
//   if (!(0x0048E880(this, &idx, key) & 0xFF)) return 0;               // GetObject: __thiscall, 2 stack args (out pointer, key), RET 8; ONLY AL is tested (`test al,al`)
//   for (k = 0; k < 200; ++k) {                                         // `esi` steps by 0xD8 until 0xA8C0 (unsigned `jc`), `ebp` counts
//       w = (uint16)[this + 0x6DE + (k*0xD8 + idx) * 2];
//       if ((w & 0x8000) && (w & 0x4000)) 0x0048EC30(this, k, idx, 1, 1);          // UpdateVisible: __thiscall, 4 stack args (RET 0x10); idx is re-read from the stack slot after the call
//   }
//   return 1;
//
// `idx` is the function's own STACK ARGUMENT SLOT: `lea ecx,[esp+0xc]` after `push edi ; push eax` is the address of [esp+4] at entry, i.e. the key argument itself, which GetObject overwrites with the
// object's index (a 4-byte dword); our version uses a 4-byte local initialised with the key (R2: the callee writes one dword, the original's room is exactly that slot).
// Same loop shape as the PS2 twin (UpdateVisible(this, k, idx, true, true) on bits 15 and 14). No global, no virtual call, x87: none. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/CCheckVisible_OnSendVisiblePing.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_OnSendVisiblePing(void* self, void* /*edx*/, uint32_t key) {
    volatile uint32_t idx = key;
    const uint32_t found = h2::callThis<uint32_t>(0x0048E880, self, const_cast<uint32_t*>(&idx), key);
    if ((found & 0xFFu) == 0u) return 0u;
    for (uint32_t k = 0; k < 200u; ++k) {
        const uint32_t i = idx;
        const uint32_t w = h2::rd<uint16_t>(self, 0x6DEu + (k * 0xD8u + i) * 2u);
        if (((w >> 15) & 1u) != 0u && ((w >> 14) & 1u) != 0u) {
            h2::callThis<uint32_t>(0x0048EC30, self, k, i, 1u, 1u);
        }
    }
    return 1u;
}

} // namespace h2::impl
