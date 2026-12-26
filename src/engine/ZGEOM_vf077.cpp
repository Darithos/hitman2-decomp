// ZGEOM vtable slot 77 -- 0x0043E380 -- release the node's resources: free a buffer, tell every child object, destroy the list object and clear its pointer.
//
//   uint32_t __thiscall ZGEOM_vf077(ZGEOM* this);                    // plain RET; EAX differs per exit path (see below)
//
// ok = this->0x8.0x005BDBA0();  if ((ok & 0xFF) == 0) return ok;                     // __thiscall, only AL is tested; EAX = the callee's whole EAX
// x = this->0x10;
// if (x != 0 && x->0x10 != 0) { 0x004029D0(x->0x10);  this->0x10->0x10 = 0; }        // __cdecl free(p); this->0x10 is RE-READ for the store
// x = this->0x10;                                                                     // re-read
// if (x->0x8 == 0) return x;                                                          // EAX = x
// loop {                                                                              // x = this->0x10 (current value)
//     y = x->0x8;  if (y == 0) break;
//     if (y.vf5() == 0) break;                                                        // slot 5 (0x14), no arguments, whole EAX tested
//     p = this->0x10->0x8.vf12(0);                                                    // slot 12 (0x30), one argument 0; this->0x10 and ->0x8 re-read
//     o = 0x0040D7D0(p);                                                              // __thiscall (ECX = p)
//     if (o != 0) o.vf16(this);                                                       // slot 16 (0x40), argument = this
//     x = this->0x10;  if (x == 0) break;
// }
// d = this->0x10->0x8;  if (d != 0) d.vf0(1);                                         // slot 0 (the "delete" with flag 1)
// x = this->0x10;  x->0x8 = 0;  return x;                                             // EAX = x (re-read at the store)
//
// EAX at the RET: the callee's EAX (first exit), x (second exit) or x re-read (normal end). The original loads this->0x10 fresh wherever it does so
// (the callees may change it): every such load is repeated here. Not reproduced: the dead `test eax,eax; jz` after `mov ecx,[eax+8]` (x was already
// dereferenced one instruction earlier). A null this->0x10 at the end faults in the original at [eax+8] as it does here.
// Verified in the function lab (tests/lab/ZGEOM_vf077.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf077(void* self, void* /*edx*/) {
    const uint32_t ok = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 8));
    if ((ok & 0xFFu) == 0) return ok;
    void* x = rdp(self, 0x10);
    if (x != nullptr) {
        void* const buf = rdp(x, 0x10);
        if (buf != nullptr) {
            h2::callCdecl<uint32_t>(0x004029D0, buf);
            wr<uint32_t>(rdp(self, 0x10), 0x10, 0u);                      // this->0x10 re-read after the call
        }
    }
    x = rdp(self, 0x10);
    if (rdp(x, 8) == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(x));
    for (;;) {                                                            // 0x43E3C2: x = this->0x10 here
        void* const y = rdp(x, 8);
        if (y == nullptr) break;
        if (h2::vcall<uint32_t>(y, 5) == 0) break;
        void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 12, 0u)));
        void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0040D7D0, p)));
        if (o != nullptr) h2::vcall<uint32_t>(o, 16, self);
        x = rdp(self, 0x10);
        if (x == nullptr) break;
    }
    void* const d = rdp(rdp(self, 0x10), 8);
    if (d != nullptr) h2::vcall<uint32_t>(d, 0, 1u);
    x = rdp(self, 0x10);
    wr<uint32_t>(x, 8, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(x));
}

} // namespace h2::impl
