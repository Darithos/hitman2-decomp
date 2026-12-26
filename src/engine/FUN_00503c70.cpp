// FUN_00503c70 -- 0x00503C70 -- load method (the twin of FUN_00503c60; no direct caller and no data reference was found): read a dword from the load stream into this+4. Returns the stream.
//
//   void* __thiscall FUN_00503c70(void* this, void* stream);     // RET 4; EAX = the callee's EAX = the stream (0x0042BDE0 ends `mov eax,esi` with esi = its ECX: all of EAX)
//
//   return 0x0042BDE0(stream, &this->dword[4]);                   // __thiscall on the STREAM (ECX = stream), one stack argument (the destination address, RET 4); ZLoadGame_op5_0042BDE0
//
// Convention from the asm only (no caller): `add ecx,4 ; push ecx ; mov ecx,[esp+8] ; call ; ret 4`. Callee-EAX: 0x0042BDE0 writes all of EAX on its only path.
// Verified in the function lab (tests/lab/FUN_00503c70.cpp): the mock writes a random dword through the pointer, so the post-state shows that this+4 was passed. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00503c70(void* self, void* /*edx*/, void* stream) {
    return h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 4);
}

} // namespace h2::impl
