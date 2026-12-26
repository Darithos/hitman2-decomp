// ZGEOM vtable slot 22 -- 0x0043C3D0 -- walk the iterator of the container at (this->0x10)->0x14 and store `value` at +0xC of the first element whose name (+0x10) matches the pattern.
//
//   uint32_t __thiscall ZGEOM_vf022(ZGEOM* this, const char* pattern, uint32_t value);     // RET 8; EAX = (this->0x10) when its +0x14 is null, otherwise 0 (see below)
//
// d = this->0x10;  if (!d) return 0;
// c = d->0x14;     if (!c) return d;                            (EAX = d: `mov eax,[edi+0x10]` is the last write to EAX before the jump)
// c.vf18(&it);                                                  (it = 12-byte iterator, the original's whole frame (`sub esp,0xc`); vf18 = begin)
// e = this->0x10->0x14.vf21(&it);                               (re-read through this each time; vf21 = next, returns the element or 0)
// while (e) {
//     if (0x005B2020(e->0x10, pattern) == 0) { e->0xC = value; return 0; }       (__fastcall(ECX = name, EDX = pattern), plain RET; match when it returns 0)
//     e = this->0x10->0x14.vf21(&it);
// }
// return 0;                                                     (every other exit leaves EAX = 0: a null vf21 result, or the zero 0x005B2020 result)
//
// Verified in the function lab (tests/lab/ZGEOM_vf022.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf022(void* self, void* /*edx*/, uint32_t pattern, uint32_t value) {
    void* const d = rdp(self, 0x10);
    if (d == nullptr) return 0u;
    void* const c = rdp(d, 0x14);
    if (c == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(d));
    uint32_t it[3];                                              // the original's frame: 12 bytes (sub esp,0xc) handed to vf18 / vf21
    h2::vcall<uint32_t>(c, 18, it);
    void* e = h2::vcall<void*>(rdp(rdp(self, 0x10), 0x14), 21, it);
    while (e != nullptr) {
        void* const name = rdp(e, 0x10);
        const uint32_t m = reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x005B2020))(name, pattern);
        if (m == 0) {
            wr<uint32_t>(e, 0x0C, value);
            return 0u;
        }
        e = h2::vcall<void*>(rdp(rdp(self, 0x10), 0x14), 21, it);
    }
    return 0u;
}

} // namespace h2::impl
