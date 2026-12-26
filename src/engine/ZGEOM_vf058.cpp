// ZGEOM vtable slot 58 -- 0x0043DB70 -- walk the children of the object at this->0x10->0x8 and return the first one whose name (obj->0x4) matches `name`.
//
//   uint32_t __thiscall ZGEOM_vf058(ZGEOM* this, const char* name);   // RET 4; EAX = the found object (pointer), else 0 (xor eax,eax: the full EAX)
//
// if (0x005BDBA0(this->0x8) has AL != 0 && (Z = this->0x10->0x8) != 0) {
//     Z->vf18(&it);                                                   // slot 18 (0x48), `it` = the 12-byte local area (sub esp,0xC)
//     h = this->0x10->0x8->vf20(&it);                                 // slot 20 (0x50); this->0x10->0x8 is re-read from memory before every call
//     while (it != 0) {                                               // `it` is tested; the handle that is looked up is the call RESULT h
//         obj = 0x0040D7D0(h);                                        // __thiscall, ECX = handle
//         if (obj == 0 || obj->0x4 == 0 || 0x005B2020(obj->0x4, name) != 0) { h = this->0x10->0x8->vf20(&it); continue; }
//         return obj;                                                 // 0x005B2020 is a __fastcall (ECX = obj->0x4, EDX = name) that returned 0
//     }
// }
// return 0;
//
// Verified in the function lab (tests/lab/ZGEOM_vf058.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// 0x005B2020: __fastcall(ECX, EDX), no stack arguments; EAX is tested by the caller.
inline uint32_t ZGEOM_vf058_call5B2020(const void* ecx, const void* edx) {
    return reinterpret_cast<uint32_t(__fastcall*)(const void*, const void*)>(h2::resolveCall(0x005B2020))(ecx, edx);
}
} // namespace

uint32_t __fastcall ZGEOM_vf058(void* self, void* /*edx*/, const void* name) {
    uint32_t frame[3];                                                  // the original's 12-byte local area
    if ((static_cast<uint8_t>(h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 0x8))) != 0u) && rdp(rdp(self, 0x10), 0x8) != nullptr) {
        h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 18, frame);
        uint32_t h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, frame);
        while (frame[0] != 0u) {
            void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(
                h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(h)))));
            if (obj != nullptr) {
                const void* const str = rdp(obj, 0x4);
                if (str != nullptr && ZGEOM_vf058_call5B2020(str, name) == 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj));
            }
            h = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 0x8), 20, frame);
        }
    }
    return 0u;
}

} // namespace h2::impl
