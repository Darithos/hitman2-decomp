// ZGEOM vtable slot 75 -- 0x0043E530 -- walk the children of the node's list object and call vf15(a1, a2) on the object behind each one.
//
//   uint32_t __thiscall ZGEOM_vf075(ZGEOM* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = the result of the last slot-20 call, or one of the early values
//
// ok = this->0x8.0x005BDBA0();  if ((ok & 0xFF) == 0) return ok;                  // __thiscall, only AL is tested; EAX = the callee's whole EAX
// list = this->0x10->0x8;  if (list == 0) return this->0x10;                       // EAX = this->0x10
// uint32_t it[3];                                                                  // 12-byte iterator state = the top of the original's 0xC-byte frame
// list.vf18(it);                                                                   // slot 18 (0x48) fills it
// e = this->0x10->0x8.vf20(it);                                                    // slot 20 (0x50): next element in EAX, cursor in it[0]
// while (it[0] != 0) {                                                             // (tested right after each vf20, the first time too)
//     o = 0x0040D7D0(e);                                                           // __thiscall (ECX = e): handle -> object, 0 if none
//     if (o != 0) o.vf15(a1, a2);                                                  // slot 15 (0x3C); a1/a2 are the raw dwords pushed again (not interpreted)
//     e = this->0x10->0x8.vf20(it);                                                // this->0x10 and ->0x8 re-read each time
// }
// return e;                                                                        // EAX = the last vf20 result
//
// Verified in the function lab (tests/lab/ZGEOM_vf075.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf075(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    // The original reserves exactly 12 bytes (sub esp,0xC; the buffer sits right below the return address); vf18 / vf20 may write all of them.
    uint32_t it[3] = {0, 0, 0};
    const uint32_t ok = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 8));
    if ((ok & 0xFFu) == 0) return ok;
    void* const x = rdp(self, 0x10);
    void* const list = rdp(x, 8);
    if (list == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(x));
    h2::vcall<uint32_t>(list, 18, it);
    uint32_t e = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
    while (it[0] != 0) {
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(e)))));
        if (o != nullptr) h2::vcall<uint32_t>(o, 15, a1, a2);
        e = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
    }
    return e;
}

} // namespace h2::impl
