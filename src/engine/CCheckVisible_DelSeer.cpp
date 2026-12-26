// CCheckVisible_DelSeer -- 0x0048E7A0 -- delete a seer: look the key up with GetSeer (0x0048E760) and, when found, clear the first dword of that seer record (this + 0x6BE + index*0x1B0).
//
//   uint32_t __thiscall CCheckVisible_DelSeer(void* this, uint32_t key);   // RET 4; EAX = what GetSeer returned, in full (nothing writes EAX after the call)
//
//   idx = key;                                          // the original passes the address of its OWN stack argument slot ([esp+4]) as the out pointer: the index overwrites the key slot
//   r = 0x0048E760(this, &idx, key);                    // __thiscall, two stack arguments (out, key), RET 8; writes the index into *out on a hit
//   if (AL(r)) [this + idx * 0x1B0 + 0x6BE] = 0;       // `imul edx,edx,0x1b0 ; mov [edx+esi+0x6be],0`, index re-read from the slot after the call
//   return r;
//
// Callee-EAX: GetSeer starts with `xor eax,eax` and ends with `mov al,..`, so it writes all of EAX on every path (0 or 1); a plain call returns it. The write happens only when AL != 0.
// Verified in the function lab (tests/lab/CCheckVisible_DelSeer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_DelSeer(void* self, void* /*edx*/, uint32_t key) {
    uint32_t idx = key;                                      // the original's out slot is its own argument slot
    const uint32_t r = h2::callThis<uint32_t>(0x0048E760, self, &idx, key);
    if ((r & 0xFFu) != 0u) h2::wr<uint32_t>(self, static_cast<uintptr_t>(idx * 0x1B0u) + 0x6BEu, 0u);
    return r;
}

} // namespace h2::impl
