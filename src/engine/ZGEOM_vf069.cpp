// ZGEOM vtable slot 69 -- 0x0043DE90 -- walk the entries of this->0x10->0x8; for every entry whose name does NOT match `name` set obj->0xC = 0 (for an entry whose handle is dead: slot 17).
//
//   uint32_t __thiscall ZGEOM_vf069(ZGEOM* this, const char* name);   // RET 4; EAX = see below
//
// Same as ZGEOM_vf068 (0x0043DDF0) except that the "no match" store is `MOV [ESI+0xC],EAX` with EAX = 0 (the 0x005B2020 result that was just tested) instead of the constant 1.
//
// r = 0x005BDBA0(this->0x8);   if (AL(r) == 0) return r;             // the callee's FULL EAX (junk in bits 8..31 is returned as is)
// rec = this->0x10;  Z = rec->0x8;  if (Z == 0) return rec;          // EAX is still the pointer rec (loaded at 0x0043DEA2)
// Z->vf18(&it);                                                      // slot 18 (0x48), `it` = the 12-byte local area (sub esp,0xC)
// p = this->0x10->0x8->vf21(&it);                                    // slot 21 (0x54) returns a pointer to a handle (or 0); this->0x10->0x8 is re-read before every call
// while (p != 0) {
//     obj = 0x0040D7D0(*p);                                          // __thiscall, ECX = handle
//     if (obj == 0)  this->0x10->0x8->vf17(&it);                     // slot 17 (0x44)
//     else if (0x005B2020(obj->0x4, name) == 0) obj->0xC = 0;        // __fastcall (ECX = obj->0x4, EDX = name); no null check of obj->0x4
//     p = this->0x10->0x8->vf21(&it);
// }
// return 0;                                                          // EAX = the vf21 result 0
//
// Verified in the function lab (tests/lab/ZGEOM_vf069.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// 0x005B2020: __fastcall(ECX, EDX), no stack arguments; EAX is tested by the caller.
inline uint32_t ZGEOM_vf069_call5B2020(const void* ecx, const void* edx) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005B2020))(ecx, edx);
}
} // namespace

uint32_t __fastcall ZGEOM_vf069(void* self, void* /*edx*/, const void* name) {
    uint32_t frame[3];                                                  // the original's 12-byte local area
    const uint32_t r0 = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8));
    if (static_cast<uint8_t>(r0) == 0u) return r0;

    void* const rec = rdp(self, 0x10);
    if (rdp(rec, 0x8) == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));

    h2::vcall<uint32_t>(rdp(rec, 0x8), 18, frame);
    uint32_t p = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 21, frame);
    while (p != 0u) {
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(
            0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0))))));
        if (obj == nullptr) {
            h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 17, frame);
        } else if (ZGEOM_vf069_call5B2020(rdp(obj, 0x4), name) == 0u) {
            wr<uint32_t>(obj, 0xC, 0u);
        }
        p = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 21, frame);
    }
    return 0u;
}

} // namespace h2::impl
