// ZCONTROL vtable slot 111 -- 0x004BF080 -- copy-from: run the base-class vf111 with the source object, then copy this->0x6C and this->0x70 from it.
//
//   uint32_t __thiscall ZCONTROL_vf111(ZCONTROL* this, ZCONTROL* src);          // RET 4; EAX = src->0x6C (the dword loaded AFTER the base call)
//
// 0x0042F6E0(this, src)                  (__thiscall: ECX = this still holds the entry value; a `jmp 0x0043F960` thunk, RET 4; result ignored)
// this->0x6C = src->0x6C;   (EAX = that value; `mov eax,[edi+0x6c]` is the last write to EAX)
// this->0x70 = src->0x70;   (loaded into ECX; the value is read after the 0x6C store, so an aliasing src == this is harmless)
// Both fields are read AFTER the base call (it may change them). Returns the 0x6C value.
// Verified in the function lab (tests/lab/ZCONTROL_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x0042F6E0, self, src);
    const uint32_t f6c = rd<uint32_t>(src, 0x6C);
    wr<uint32_t>(self, 0x6C, f6c);
    const uint32_t f70 = rd<uint32_t>(src, 0x70);
    wr<uint32_t>(self, 0x70, f70);
    return f6c;
}

} // namespace h2::impl
