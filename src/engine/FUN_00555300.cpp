// FUN_00555300 -- 0x00555300 -- saveinv.cpp: reads five record tables of the saved inventory from a memory reader `r` (stack argument) into the five lists
// of `this` (at this+0, +0xC, +0x18, +0x24, +0x30).
//
//   uint32_t __thiscall FUN_00555300(void* this, void* r);   // RET 4. No direct caller resolved here.
//
//   0x005529C0(r);                                   (thiscall RET 0: r->pos = 0; ECX survives it, the original does not reload ECX before the next call)
//   for each table (tag, size, add, list) of
//       (0x0065C85C, 0xB1, 0x005558C0, this + 0x00), (0x0065C854, 0x84, 0x00555A50, this + 0x0C), (0x0065C850, 0x84, 0x00555B80, this + 0x18),
//       (0x0065C848, 0xBC, 0x00555CB0, this + 0x24), (0x0065C84C, 0x88, 0x00555E30, this + 0x30):
//     rec.first = tag;                               (a dword store into the record buffer before the count is read: the original does it, the reads may overwrite it)
//     if (0x00552900(r, &count, 4) != 4) return AL = 0;          (0x00552900: thiscall RET 8, copy n bytes out of the reader, returns n or 0)
//     for (i = 0; i < count /*read once, signed*/; ++i) {
//         if (0x00552900(r, &rec, size) != size) return AL = 0;
//         add(list, &rec);                           (thiscall RET 4)
//     }
//   return AL = 1;
//
// Frame: count at ESP+0x10 and the record buffer at ESP+0x14 .. +0xD0 of the original's 0xC0-byte frame: one 0xC0-byte local here (R2; 0xBC = the biggest record).
// EAX AT THE RET: `mov al,1` / `xor al,al`; bits 8..31 are the EAX of the last call (0x00552900 or the table's add function; after `cmp eax,4` with a
// count <= 0 that is 4 >> 8 = 0). 0x00552900 writes EAX on both of its paths; the add callees are direct calls whose EAX is kept as the original keeps it.
// Pad 0x005553EE(2 bytes `mov edi,edi`, executed when the third table's count > 0) is not reproduced.
// Verified in the function lab (tests/lab/FUN_00555300.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555300(void* self, void* /*edx*/, void* r) {
    struct Table { uint32_t tag; uint32_t size; uintptr_t add; uint32_t list; };
    static const Table kTables[] = {
        {0x0065C85Cu, 0xB1u, 0x005558C0u, 0x00u}, {0x0065C854u, 0x84u, 0x00555A50u, 0x0Cu}, {0x0065C850u, 0x84u, 0x00555B80u, 0x18u},
        {0x0065C848u, 0xBCu, 0x00555CB0u, 0x24u}, {0x0065C84Cu, 0x88u, 0x00555E30u, 0x30u},
    };
    alignas(4) uint8_t frame[0xC0];
    uint8_t* const count = frame;
    uint8_t* const rec = frame + 4;
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x005529C0, r);
    uint32_t eax = 0;
    for (const Table& tb : kTables) {
        h2::wr<uint32_t>(rec, 0, tb.tag);
        eax = h2::callThis<uint32_t>(0x00552900, r, count, 4u);
        if (eax != 4u) return eax & 0xFFFFFF00u;
        const int32_t n = h2::rd<int32_t>(count, 0);
        for (int32_t i = 0; i < n; ++i) {
            eax = h2::callThis<uint32_t>(0x00552900, r, rec, tb.size);
            if (eax != tb.size) return eax & 0xFFFFFF00u;
            eax = h2::callThis<uint32_t>(tb.add, t + tb.list, rec);
        }
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
