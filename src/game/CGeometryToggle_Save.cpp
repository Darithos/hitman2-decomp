// CGeometryToggle::Save -- 0x004D4A60 -- write the geometry toggle state to a save stream (geometrytoggle.cpp).
//
//   uint32_t __thiscall CGeometryToggle_Save(CGeometryToggle* this, ZSaveGame* save);   // RET 4; AL = 1, bits 8..31 = result of the last call
//
//   this+8 &= ~0x40;                                                  (the AND result is written back before the first call)
//   0x0042BFF0(save, this+0x72)   write through a POINTER argument, __thiscall, RET 4  (callee asm: vcall slot 8 of the stream, returns its this)
//   0x0042BFF0(save, this+0x11E)
//   0x0042BE00(save, (uint32_t)*(uint8_t*)(this+0x1CC))   write a byte value (zero-extended), __thiscall, RET 4
//   return true;
//
// EAX AT THE RET: the original ends `mov al,1` after the 0x0042BE00 call: only AL is written, bits 8..31 = the EAX of that call. 0x0042BE00 is a direct callee whose
// every path ends `mov eax,esi` (returns its `this`, read from its asm), so no preload thunk is needed; the result is returned as (r & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/CGeometryToggle_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CGeometryToggle_Save(void* self, void* /*edx*/, void* save) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BFF0, save, base + 0x72u);
    h2::callThis<uint32_t>(0x0042BFF0, save, base + 0x11Eu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, save, static_cast<uint32_t>(rd<uint8_t>(self, 0x1CC)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
