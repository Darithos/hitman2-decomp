// ZGEOM vtable slot 117 -- 0x0043E2E0 -- clear a flag on the node, then walk the children until one passes the "flag 1 set, flag 4 clear" test, and set the flag again.
//
//   uint32_t __thiscall ZGEOM_vf117(ZGEOM* this);                    // plain RET; EAX = the result of the last call (see below)
//
// n = this->0x8;  n.0x005BBFA0(0, 0x800000);                         // __thiscall, RET 8 (result ignored)
// if (n.0x005BDBA0() low byte != 0) {                                // __thiscall, only AL is tested
//     list = this->0x10->0x8;                                        // re-read from memory before every virtual call
//     if (list != 0) {
//         uint32_t it[3];                                            // 12-byte iterator state, the top of the original's 0xC-byte frame (its return address follows)
//         list.vf18(it);                                             // slot 18 (0x48) fills it
//         e = this->0x10->0x8.vf20(it);                              // slot 20 (0x50): next element in EAX, cursor in it[0]
//         while (it[0] != 0) {
//             o = 0x0040D7D0(e);                                     // __thiscall (ECX = e): handle -> object, 0 if none
//             if (o != 0 && (o->0x20 & 1) && !(o->0x8 & 4)) return o;    // EAX = o
//             e = this->0x10->0x8.vf20(it);
//         }
//     }
// }
// return this->0x8.0x005BBFA0(0x800000, 0);                         // the second call (arguments swapped); EAX = its result
//
// EAX at the RET: the result of the last 0x005BBFA0 call on the fall-out paths, the object pointer from 0x0040D7D0 on the early exit. Verified in the
// function lab (tests/lab/ZGEOM_vf117.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf117(void* self, void* /*edx*/) {
    // The original reserves exactly 12 bytes (sub esp,0xC; the buffer sits right below the return address); vf18 / vf20 may write all of them.
    uint32_t it[3] = {0, 0, 0};
    h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0u, 0x00800000u);
    const uint32_t ok = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 8));
    if ((ok & 0xFFu) != 0) {
        void* list = rdp(rdp(self, 0x10), 8);
        if (list != nullptr) {
            h2::vcall<uint32_t>(list, 18, it);
            uint32_t e = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
            while (it[0] != 0) {
                void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(e)))));
                if (o != nullptr && (rd<uint8_t>(o, 0x20) & 1u) != 0 && (rd<uint8_t>(o, 8) & 4u) == 0)
                    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
                e = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
            }
        }
    }
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0x00800000u, 0u);
}

} // namespace h2::impl
