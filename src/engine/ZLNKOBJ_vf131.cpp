// ZLNKOBJ vtable slot 131 -- 0x0047EC20 -- refresh the records from their source objects, then release every node of the list object at this+0x18.
//
//   uint32_t __thiscall ZLNKOBJ_vf131(ZLNKOBJ* this);                        // RET; RETURNS 0, or the last-read record count (see EAX AT THE RET), callers read EAX
//
// list = this->+0x18.  if (list == 0) return 0;
// this.vf149();                                                              // slot 149 (0x254), no stack args, plain RET
// records = this->+0x1C re-read for every record (24-byte stride), count = this->+0x20 (re-read after every record; the loop ends on index == count; skipped if 0):
//     if (byte at rec+4 & 1) {
//         dword at rec+0 = float at ( dword at rec+0x14 ) + 4                // FLD m32 / FSTP m32 round trip: a signalling NaN comes out quiet (done with the same x87 instructions in __asm)
//         this.vf198(index, 0);                                              // slot 198 (0x318), RET 8
//     }
// list = this->+0x18 (re-read);  if (list == 0) return <last count>;
// it[3] (a 12-byte iterator buffer on the stack, exactly the original's 0xC-byte frame);
// list.vf18(it);                                                             // slot 18 (0x48), RET 4: begin
// node = this->+0x18 . vf21(it);                                             // slot 21 (0x54), RET 4: next
// while (node != 0) { callThis(0x0047B920, node + 4, 1);                      // __thiscall RET 4
//                     this->+0x18 . vf17(it);                                // slot 17 (0x44), RET 4
//                     node = this->+0x18 . vf21(it); }                       // the list field is re-read (and its vtable fetched) before every virtual call
// EAX AT THE RET: 0 when there is no list at entry, or when slot 21 returned 0 (the loop-ending TEST leaves EAX == 0); when the list field turned 0 during the
// record loop the original's EAX is still the last `mov eax,[this+0x20]` of that loop (the last-read count; 0 if the count was 0).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {

// 0x0047EC55 / 0x0047EC5A: FLD float ptr [src]; FSTP float ptr [dst] -- the original's own x87 copy (signalling NaN -> quiet NaN).
void __cdecl ZLNKOBJ_vf131_copyF32(void* dst, const void* src) {
    __asm {
        mov   edx, src
        mov   eax, dst
        fld   dword ptr [edx]
        fstp  dword ptr [eax]
    }
}

} // namespace

uint32_t __fastcall ZLNKOBJ_vf131(void* self, void* /*edx*/) {
    if (rd<uint32_t>(self, 0x18) == 0) return 0u;
    h2::vcall<uint32_t>(self, 149);
    uint32_t n = rd<uint32_t>(self, 0x20);
    if (n != 0) {
        uint32_t i = 0;
        uint32_t off = 0;
        do {
            uint8_t* const rec = static_cast<uint8_t*>(rdp(self, 0x1C)) + off;
            if ((rd<uint8_t>(rec, 0x04) & 1) != 0) {
                const uint8_t* const src = static_cast<const uint8_t*>(rdp(rec, 0x14));
                ZLNKOBJ_vf131_copyF32(rec, src + 4);
                h2::vcall<uint32_t>(self, 198, i, 0u);
            }
            n = rd<uint32_t>(self, 0x20);
            ++i;
            off += 0x18;
        } while (i != n);
    }
    void* const list = rdp(self, 0x18);
    if (list == nullptr) return n;
    uint32_t it[3];                                                        // the original reserves 0xC bytes for the iterator buffer
    h2::vcall<uint32_t>(list, 18, it);
    uint32_t node = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
    while (node != 0) {
        h2::callThis<uint32_t>(0x0047B920, reinterpret_cast<const void*>(static_cast<uintptr_t>(node + 4)), 1u);
        h2::vcall<uint32_t>(rdp(self, 0x18), 17, it);
        node = h2::vcall<uint32_t>(rdp(self, 0x18), 21, it);
    }
    return 0u;
}

} // namespace h2::impl
