// FUN_00409660 -- 0x00409660 -- actions.cpp: for every record id the enumerator at this+0x25 yields, walk the record's node list and shift the weight dword at +0x19 of every node owned by an action base
// (kind 0): shifted left / right by one depending on the flag byte a1 and on whether the owner is `this`.
//
//   uint32_t __thiscall FUN_00409660(void* this, uint8_t a1);   // RET 4; EAX = entry EAX when this+0x25 == 0, else 0
//
//   e = [this+0x25];  if (!e) return entryEax;                      // `jz` to the epilogue with EAX never written
//   e.vf18(&it); id = e.vf20(&it);                                 // slots 0x48 / 0x50, one stack argument each (12-byte local iterator); the list pointer is re-read before every vf20
//   while (it.first != 0) {
//       T = 0x00409AE0(this+4)->[+0x15]->[+4];                      // __thiscall, plain RET, writes all of EAX; the table: 10-byte records, list head at +4 (id*10 + 4)
//       for (n = [T + id*10 + 4]; n; n = [n+5]) { r = [n]; if ([r] == 0) { p = [r+4]; w = [p+0x19];
//             w = (p == this) ? (a1 ? w << 1 : w >> 1 (sar)) : (a1 ? (w << 1) | 1 : w >> 1 (sar));  [p+0x19] = w; } }
//       id = e.vf20(&it); }
//   return 0;                                                       // EAX = the tested-zero iterator dword on both loop exits
//
// The original's `lea esp,[esp]` filler at 0x0040969C (4 bytes) is not reproduced: pad 0040969C(4 bytes, skipped).
// Convention: __thiscall, one stack argument (only its low byte is read: `mov bl,[esp+0x1c]`), RET 4; the second parameter is entryEax (the hook stub copies the caller's EAX into EDX).
// No callee result reaches EAX. Slots 18 / 20 belong to the list object (receiver class not identified).
// Verified in the function lab (tests/lab/FUN_00409660.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409660(void* self, uint32_t entryEax, uint32_t a1) {
    void* const e = h2::rdp(self, 0x25);
    if (e == nullptr) return entryEax;
    const uint8_t flag = static_cast<uint8_t>(a1);
    uint8_t it[0xC];
    h2::vcall<uint32_t>(e, 18, static_cast<void*>(it));
    uint32_t id = h2::vcall<uint32_t>(h2::rdp(self, 0x25), 20, static_cast<void*>(it));
    while (h2::rd<uint32_t>(it, 0) != 0u) {
        void* const a = h2::callThis<void*>(0x00409AE0, static_cast<uint8_t*>(self) + 4);
        void* const tab = h2::rdp(h2::rdp(a, 0x15), 4);
        void* node = h2::rdp(tab, id * 10u + 4u);
        while (node != nullptr) {
            void* const rec = h2::rdp(node, 0);
            if (h2::rd<uint32_t>(rec, 0) == 0u) {
                void* const p = h2::rdp(rec, 4);
                uint32_t w = h2::rd<uint32_t>(p, 0x19);
                if (p == self) {
                    w = flag ? (w << 1) : static_cast<uint32_t>(static_cast<int32_t>(w) >> 1);
                } else {
                    w = flag ? ((w << 1) | 1u) : static_cast<uint32_t>(static_cast<int32_t>(w) >> 1);
                }
                h2::wr<uint32_t>(p, 0x19, w);
            }
            node = h2::rdp(node, 5);
        }
        id = h2::vcall<uint32_t>(h2::rdp(self, 0x25), 20, static_cast<void*>(it));
    }
    return 0u;
}

} // namespace h2::impl
