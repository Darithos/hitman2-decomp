// FUN_00503c60 -- 0x00503C60 -- save method (slot 0 of the vtable 0x00656AD4 that FUN_00503c40 installs; referenced as data only): write the dword this+4 to the save stream. Returns the stream.
//
//   void* __thiscall FUN_00503c60(void* this, void* stream);     // RET 4; EAX = the callee's EAX = the stream (0x0042BDC0 ends `mov eax,esi` with esi = its ECX: all of EAX)
//
//   return 0x0042BDC0(stream, this->dword[4]);                    // __thiscall on the STREAM (ECX = stream), one stack argument (RET 4); ZSaveGame_op6_0042BDC0
//
// Convention from the asm: `mov eax,[ecx+4] ; mov ecx,[esp+4] ; push eax ; call ; ret 4` (no caller: vtable slot only). Callee-EAX: 0x0042BDC0 writes all of EAX on its only path.
// Verified in the function lab (tests/lab/FUN_00503c60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00503c60(void* self, void* /*edx*/, void* stream) {
    const uint32_t v = h2::rd<uint32_t>(self, 4);
    return h2::callThis<uint32_t>(0x0042BDC0, stream, v);
}

} // namespace h2::impl
