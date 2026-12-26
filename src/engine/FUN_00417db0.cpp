// FUN_00417db0 -- 0x00417DB0 -- sysinterfaceps2.cpp method: walks the list object embedded at this+0x1D5F with a stack iterator, asks every element (virtual slot 1) whether it is finished and
// removes the first finished one with this->vtable[16](element), then restarts the walk from the beginning; returns when the walk ends without a hit.
//
//   uint32_t __thiscall FUN_00417db0(void* this);        // plain RET, no stack argument; EAX = 0 after a walk (the `it[0]` just tested is 0), else the CALLER's EAX (entryEax)
//
//   list = this + 0x1D5F;
//   for (;;) {
//       if (list == 0) return entryEax;                           // `test esi,esi ; jz`: the only path that never writes EAX (list is invariant: only possible on the first round)
//       list->vtable[18](&it);                                    // offset 0x48, ECX = list, ONE argument = the 12-byte stack iterator (the local frame is exactly 12 bytes)
//       e = list->vtable[20](&it);                                // offset 0x50, ONE argument = &it, returns the element pointer
//       for (;;) {
//           if (it[0] == 0) return 0;                             // `mov eax,[esp+0xC] ; test eax,eax ; jz`: EAX = it[0] = 0
//           if ((uint8_t)e->vtable[1]() != 0) { this->vtable[16](e); break; }          // offset 0x04 (no argument; only AL is tested), then offset 0x40 with ONE argument
//           e = list->vtable[20](&it);
//       }
//   }
//
// Rule (h): the original has `mov edi,edi` (2 bytes) at 0x00417DBE before the loop head: pad 0x00417DB0(2 bytes, skipped). Mixed-pop: pushes are 1/1/0/1 and each is popped by its own call;
// all receivers are objects whose vtable is not stored here: `receiver unknown slot 18`, `receiver unknown slot 20`, `receiver unknown slot 1`, `receiver unknown slot 16`.
// The result of slot 20 is used as an object pointer (not returned), so no callee-EAX preload is needed. `this+0x1D5F` is an odd (unaligned) address, computed with `lea`.
// Verified in the function lab (tests/lab/FUN_00417db0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417db0(void* self, uint32_t entryEax) {
    void* const list = static_cast<uint8_t*>(self) + 0x1D5F;
    for (;;) {
        if (list == nullptr) return entryEax;
        uint32_t it[3];                                                              // the original's 12-byte local frame
        h2::vcall<uint32_t>(list, 18, static_cast<void*>(it));                       // vtable 0x48
        void* e = h2::vcall<void*>(list, 20, static_cast<void*>(it));                // vtable 0x50
        for (;;) {
            if (it[0] == 0) return 0u;
            if ((h2::vcall<uint32_t>(e, 1) & 0xFFu) != 0) {                          // vtable 0x04, only AL tested
                h2::vcall<uint32_t>(self, 16, e);                                    // vtable 0x40
                break;
            }
            e = h2::vcall<void*>(list, 20, static_cast<void*>(it));
        }
    }
}

} // namespace h2::impl
