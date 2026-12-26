// ZGEOM vtable slot 6 -- 0x0043BC30 -- load: read this->0x14 and a second dword from the load game; when that dword is non-zero call vf17 and store it at (this->0x10)->0x18.
//
//   uint32_t __thiscall ZGEOM_vf006(ZGEOM* this, ZLoadGame* load);                    // RET 4; EAX = 1 (nothing loaded) or ((this->0x10 read after vf17) & 0xFFFFFF00) | 1
//
// load >> &this->0x14;                                          (0x0042BDE0, __thiscall on the load game, one stack arg: a pointer the callee writes 4 bytes through)
// load >> &v;                                                   (v is the ARGUMENT SLOT of the original (`lea ecx,[esp+0xc]`): it holds the `load` pointer until the callee overwrites it)
// if (v != 0) { this.vf17();  (this->0x10)->0x18 = v;  return ((uint32_t)this->0x10 & 0xFFFFFF00) | 1; }      (this->0x10 is read AFTER vf17; EAX is that pointer, then `mov al, 1`)
// return 1;                                                     (EAX = v = 0, then `mov al, 1`)
//
// vf17 is ZGEOM_vf017 (allocates this->0x10 when it is null). Verified in the function lab (tests/lab/ZGEOM_vf006.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf006(void* self, void* /*edx*/, void* load) {
    // v is the original's stack argument slot (4 bytes): the callee writes one dword through the pointer; if it does not write, the slot still holds `load`.
    uint32_t v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(load));
    h2::callThis<uint32_t>(0x0042BDE0, load, static_cast<uint8_t*>(self) + 0x14);
    h2::callThis<uint32_t>(0x0042BDE0, load, &v);
    if (v == 0) return 1u;
    h2::vcall<uint32_t>(self, 17);
    void* const p = rdp(self, 0x10);
    wr<uint32_t>(p, 0x18, v);
    return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
