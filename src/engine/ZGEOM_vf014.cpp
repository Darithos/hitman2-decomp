// ZGEOM vtable slot 14 -- 0x0043BA00 -- walk the list object at this->0x10->8 and, for every element, either call this.vf65(element object, its field 0x10) or remove the element.
//
//   uint32_t __thiscall ZGEOM_vf014(ZGEOM* this);        // plain RET; EAX = the value the original leaves (callers may read it), see below
//
// if (!(uint8_t)0x005BDBA0(this->8)) return <that full EAX>;                  (__thiscall, no stack args; only AL is tested)
// P = this->0x10;  Q = P->8;  if (!Q) return P;                               (EAX = P: the `mov eax,[esi+0x10]` before the test)
// Q.vf18(&cookie);  e = Q'.vf20(&cookie);  if (!cookie[0]) return e;          (Q' = this->0x10->8 RE-READ; cookie = 3-dword local, `sub esp,0xC`)
// do {
//     r = 0x0040D7D0(e);                                                      (__thiscall on the element handle, no stack args; whole EAX tested)
//     if (r == 0) Q''.vf17(&cookie);  else this.vf65(r, r->0x10);             (r->0x10 is read with the object pointer r; Q'' / the vtable of this re-read at each use)
//     e = Q'''.vf20(&cookie);
// } while (cookie[0]);                                                        (the dword at the cookie is re-read after each vf20 call)
// return e;
// EAX at every exit (R1): AL==0 exit = the full result of 0x005BDBA0; Q==null exit = P (this->0x10); every other exit = the result of the LAST Q.vf20 call.
// The results of vf18 / vf17 / vf65 are overwritten and never returned. (Same walk as ZGEOM_vf013, which passes its stack argument instead of r->0x10 to vf66.)
// Verified in the function lab (tests/lab/ZGEOM_vf014.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf014(void* self, void* /*edx*/) {
    uint32_t eax = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 8));
    if ((eax & 0xFFu) == 0) return eax;
    void* const p = rdp(self, 0x10);
    eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));      // EAX = P at the `jz` below
    void* q = rdp(p, 8);
    if (q == nullptr) return eax;
    uint32_t cookie[3];                                               // the original's 12-byte local (sub esp,0xC), passed to the list methods
    h2::vcall<void>(q, 18, &cookie[0]);
    q = rdp(rdp(self, 0x10), 8);
    eax = h2::vcall<uint32_t>(q, 20, &cookie[0]);
    if (cookie[0] == 0) return eax;
    for (;;) {
        const uint32_t r = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(eax)));
        if (r == 0) {
            q = rdp(rdp(self, 0x10), 8);
            h2::vcall<void>(q, 17, &cookie[0]);
        } else {
            const uint32_t f = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0x10);
            h2::vcall<void>(self, 65, r, f);
        }
        q = rdp(rdp(self, 0x10), 8);
        eax = h2::vcall<uint32_t>(q, 20, &cookie[0]);
        if (cookie[0] == 0) return eax;
    }
}

} // namespace h2::impl
