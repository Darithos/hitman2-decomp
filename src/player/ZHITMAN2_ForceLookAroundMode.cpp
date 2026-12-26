// ZHITMAN2_ForceLookAroundMode -- 0x005207A0 -- switch to look-around mode (PS2: PushControlMode(3), flags 0x12F0 / 0x1314 = 1, 0x12F4 = (mode-stack top == 1)). Callers: WantControl (0x0052C5E9, 0x0052C627),
// ClassFrameUpdate (0x00516541), OperateObject (0x00515873) and a data-table slot (0x0056FFE3): `mov ecx,this ; call`.
//
//   uint32_t __thiscall ZHITMAN2_ForceLookAroundMode(void* this);       // plain RET, no stack argument; EAX = the result of 0x00520840
//
//   this->0x11E1 = ([this+0x11F0] == 1) ? 1 : 0 ;        // byte; the dword at +0x11F0 is the top of the control-mode stack
//   r = 0x00520840(this, 3) ;                             // __thiscall, ONE stack argument (RET 4), ECX = this: PushControlMode(3)
//   this->0x11E0 = 1 ;  this->0x11EF = 1 ;               // bytes
//   return r ;
//
// EAX AT THE RET: the result of 0x00520840 untouched: it ends `mov eax,[esp+8]` right before its only `ret 4`, so EAX is written in full on its single path (callee-EAX rule checked: not leaky).
// EBX is saved and restored (`push ebx ... pop ebx`); it only holds the constant 1 for the stores.
// Verified in the function lab (tests/lab/ZHITMAN2_ForceLookAroundMode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_ForceLookAroundMode(void* self, void* /*edx*/) {
    const uint32_t top = h2::rd<uint32_t>(self, 0x11F0);
    h2::wr<uint8_t>(self, 0x11E1, top == 1u ? 1u : 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x00520840, self, 3u);
    h2::wr<uint8_t>(self, 0x11E0, 1u);
    h2::wr<uint8_t>(self, 0x11EF, 1u);
    return r;
}

} // namespace h2::impl
