// ZEditorGroup constructor -- 0x0043EEF0 -- run the base (ZGROUP) constructor 0x0043EFB0 with the same three arguments, then set the ZEditorGroup vtable.
//
//   ZEditorGroup* __thiscall ZEditorGroup_ctor(ZEditorGroup* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0043EFB0(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00641508                (vtable)
// The store comes AFTER the base constructor call (it writes the ZGROUP vtable itself). Returns this.
// Verified in the function lab (tests/lab/ZEditorGroup_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEditorGroup_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00641508u);
    return self;
}

} // namespace h2::impl
