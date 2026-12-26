// ZCubeGrid vtable slot 111 -- 0x00438B80 -- forward the argument to the virtual method at slot 19 (through the thunk 0x0043C870), then call virtual slot 46 with 1.
//
//   uint32_t __thiscall ZCubeGrid_vf111(ZCubeGrid* this, uint32_t arg);        // RET 4; EAX = the result of the virtual call at slot 46 (0xB8), see below
//
// 0x0043C870(this, arg)                  (__thiscall, one stack arg popped by the target: the thunk is `mov eax,[ecx]; jmp [eax+0x4c]` = virtual slot 19; result ignored)
// return this->vtbl[46](this, 1)         (`mov edx,[esi]; push 1; mov ecx,esi; call [edx+0xB8]`: the vtable pointer is RE-READ after the first call; the result of this LAST call stays in EAX)
//
// EAX: slot 46 resolves to 0x0043D240 in every vtable that uses this function (ZCubeGrid 0x00640A80, ZCubeGridParticles 0x00644530, ZParticleBox 0x00644748). That method starts
// `mov al,[esp+4]; test al,al; mov eax,[ecx+0x14]` and every path leaves the full dword (this+0x14, possibly with a bit set / cleared) in EAX before its RET 4, so EAX is
// always fully written: a plain virtual call is exact, no preload thunk needed. The slot-19 target (0x0043BEA0) ends in RET 4 and its result is overwritten.
// Verified in the function lab (tests/lab/ZCubeGrid_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCubeGrid_vf111(void* self, void* /*edx*/, uint32_t arg) {
    h2::callThis<void>(0x0043C870, self, arg);
    return h2::vcall<uint32_t>(self, 46, 1u);
}

} // namespace h2::impl
