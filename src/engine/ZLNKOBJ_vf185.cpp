// ZLNKOBJ vtable slot 185 -- 0x0047F520 -- find the "EMAN" (name) chunk in a chunk list, register that name with the engine object at g_pSysInterface+0x98 and feed the id to vf71.
//
//   uint32_t __thiscall ZLNKOBJ_vf185(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, const void* list);     // RET 0x10 (4 stack args; only the 4th is read)
//
// str = 0;
// fl = list->4;                                                   // dword flags: only a NEGATIVE value (bit 31) means "has chunks"
// if (fl < 0) {
//     e = (fl & 0x40000000) ? list + list->0x10*4 + 0x14 : list + 0x10;      // first chunk (wrapping 32-bit arithmetic)
//     n = list->0xC;                                              // signed chunk count
//     if (e != 0 && n > 0) do {
//         if (e->0 == 0x4E414D45 /* "EMAN" */) {
//             f = e->4 & 0xC0000000;
//             str = (f == 0x40000000 || f == 0x80000000 || f == 0xC0000000) ? e + e->8 : e + 8;      // the three non-zero flag values: an offset from the chunk, else the data right after the header
//             break;
//         }
//         e += e->4 & 0x3FFFFFFF;  --n;                           // next chunk; the loop ends when n <= 0
//     } while (n > 0);
// }
// id = 0x004206E0(ECX = [0x006A8C64]->0x98, str, 0, &0x006877F4 /* address of a .data global */, 0x690);       // __thiscall, 4 stack args (RET 0x10), only AX is used
// this.vf71(id & 0xFFFF, 0, 0);                                   // vtable +0x11C, 3 stack args
// return result_of_vf71 & 0xFFFFFF00;                             // `xor al,al`: AL = 0, bits 8..31 are whatever vf71 returned
// Callee-EAX: EAX bits 8..31 are the result of the virtual call this.vf71 (receiver = this: ZLNKOBJ and its descendants; the audit finds no slot-71 target that leaves EAX untouched, so a plain call
// is exact). 0x004206E0's result only feeds AX (zero-extended), it is a full-EAX writer on every path (audit: not leaky).
// Global read: 0x006A8C64 (pointer, read once; the engine object at +0x98 is only passed on). 0x006877F4 is passed as an ADDRESS (h2::gaddr).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf185.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf185(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, const void* list) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(list));
    uint32_t str = 0u;
    const uint32_t fl = h2::rd<uint32_t>(list, 4);
    if (static_cast<int32_t>(fl) < 0) {
        uint32_t e;
        if (fl & 0x40000000u) e = base + h2::rd<uint32_t>(list, 0x10) * 4u + 0x14u;
        else e = base + 0x10u;
        if (e != 0u) {
            int32_t n = h2::rd<int32_t>(list, 0xC);
            if (n > 0) {
                for (;;) {
                    const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
                    if (h2::rd<uint32_t>(ep, 0) == 0x4E414D45u) {
                        const uint32_t f = h2::rd<uint32_t>(ep, 4) & 0xC0000000u;
                        if (f == 0x40000000u || f == 0x80000000u || f == 0xC0000000u) str = e + h2::rd<uint32_t>(ep, 8);
                        else str = e + 8u;
                        break;
                    }
                    e += h2::rd<uint32_t>(ep, 4) & 0x3FFFFFFFu;
                    --n;
                    if (n <= 0) break;
                }
            }
        }
    }
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, str, 0u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006877F4))), 0x690u);
    const uint32_t r = h2::vcall<uint32_t>(self, 71, id & 0xFFFFu, 0u, 0u);
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
