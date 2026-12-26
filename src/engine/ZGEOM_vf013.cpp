// ZGEOM vtable slot 13 -- 0x0043B970 -- walk the list object at this->0x10->8 and, for every element, either call this.vf66(element object, arg) or remove the element.
//
//   uint32_t __thiscall ZGEOM_vf013(ZGEOM* this, uint32_t arg);        // RET 4; EAX = the value the original leaves (callers may read it), see below
//
// if (!(uint8_t)0x005BDBA0(this->8)) return <that full EAX>;                  (__thiscall, no stack args; only AL is tested)
// P = this->0x10;  Q = P->8;  if (!Q) return P;                               (EAX = P: the `mov eax,[esi+0x10]` before the test)
// Q.vf18(&cookie);  e = Q'.vf20(&cookie);  if (!cookie[0]) return e;          (Q' = this->0x10->8 RE-READ; cookie = 3-dword local, `sub esp,0xC`)
// do {
//     r = 0x0040D7D0(e);                                                      (__thiscall on the element handle, no stack args; whole EAX tested)
//     if (r == 0) Q''.vf17(&cookie);  else this.vf66(r, arg);                 (Q'' / the vtable of this: re-read from memory at each use)
//     e = Q'''.vf20(&cookie);
// } while (cookie[0]);                                                        (the dword at the cookie is re-read after each vf20 call)
// return e;
// EAX at every exit (R1): AL==0 exit = the full result of 0x005BDBA0; Q==null exit = P (this->0x10); every other exit = the result of the LAST Q.vf20 call.
// The results of vf18 / vf17 / vf66 are overwritten and never returned. EDI/ESI are saved and restored by the original. `arg` is read once at the start.
// Verified in the function lab (tests/lab/ZGEOM_vf013.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf013(void* self, void* /*edx*/, uint32_t arg) {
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
            h2::vcall<void>(self, 66, r, arg);
        }
        q = rdp(rdp(self, 0x10), 8);
        eax = h2::vcall<uint32_t>(q, 20, &cookie[0]);
        if (cookie[0] == 0) return eax;
    }
}

} // namespace h2::impl
