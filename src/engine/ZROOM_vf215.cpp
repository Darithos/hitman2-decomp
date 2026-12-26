// ZROOM::vf215 -- 0x0044E990 -- collect objects of the list at this->0x9B into the array [out, end): the ones whose type flag 0x800000 is set, plus --
// for entries flagged 0x100000 whose sub-object answers vf163 with bit 0x10000 -- those of their children.
//
//   uint32_t __thiscall ZROOM_vf215(ZROOM* this, uint32_t out, uint32_t end);                          // RET 8; the advanced output pointer
//
// flags(x) = x->0x54 ? *(uint32_t*)(*(x->0x54 + 0xC) + 0x23) : 0x200002;                              // unaligned read
// list = this->0x9B (unaligned);  if (!list) return out;  list.vf18(&cookie);  r = list.vf20(&cookie);  if (!cookie) return out;
// for (;;) {
//     if (end <= cursor) return cursor;                                                               // unsigned
//     s = r->0x54;
//     if (flags(r) & 0x800000) { if (cursor < end) *cursor++ = r; }
//     else if (flags(r) & 0x100000) if (s.vf163() & 0x10000) for (cur = s->0x8; cur; s.vf21(&cur)) if ((flags(cur) & 0x800000) && cursor < end) *cursor++ = cur;
//     r = this->0x9B.vf20(&cookie);  if (!cookie) return cursor;
// }
// (`cookie` is a 12-byte local, `cur` a 4-byte one; only their addresses are passed.) Verified in the function lab (tests/lab/ZROOM_vf215.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static uint32_t flagsOf(void* x) {
    void* const s = rdp(x, 0x54);
    if (s == nullptr) return 0x200002u;
    return rd<uint32_t>(rdp(s, 0xC), 0x23);
}

uint32_t __fastcall ZROOM_vf215(void* self, void* /*edx*/, uint32_t out, uint32_t end) {
    uint32_t cursor = out;
    void* list = rdp(self, 0x9B);
    if (list == nullptr) return out;
    uint32_t cookie[3];
    h2::vcall<void>(list, 18, &cookie[0]);
    list = rdp(self, 0x9B);
    void* r = h2::vcall<void*>(list, 20, &cookie[0]);
    if (cookie[0] == 0) return out;
    for (;;) {
        if (end <= cursor) return cursor;
        void* const s = rdp(r, 0x54);
        const uint32_t fl = flagsOf(r);
        if ((fl & 0x800000u) != 0) {
            if (cursor < end) {
                wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cursor)), 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r)));
                cursor += 4;
            }
        } else if ((fl & 0x100000u) != 0) {
            if ((h2::vcall<uint32_t>(s, 163) & 0x10000u) != 0) {
                uint32_t cur = rd<uint32_t>(s, 0x8);
                while (cur != 0) {
                    if ((flagsOf(reinterpret_cast<void*>(static_cast<uintptr_t>(cur))) & 0x800000u) != 0 && cursor < end) {
                        wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cursor)), 0, cur);
                        cursor += 4;
                    }
                    h2::vcall<void>(s, 21, &cur);
                }
            }
        }
        list = rdp(self, 0x9B);
        r = h2::vcall<void*>(list, 20, &cookie[0]);
        if (cookie[0] == 0) return cursor;
    }
}

} // namespace h2::impl
