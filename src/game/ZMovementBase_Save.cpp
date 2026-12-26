// ZMovementBase_Save -- 0x00458140 -- ZMovementBase::Save(stream): write this+0xC to the save stream with `operator<<(ZSaveGame*, int)` and report success.
//
//   uint32_t __thiscall ZMovementBase_Save(void* this, void* stream);     // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x0042BDC0 (`mov al,1` writes only AL)
//
//   v = this[+0xC];                         // read BEFORE the call
//   r = 0x0042BDC0(stream, v);              // __thiscall on the STREAM (ECX = stream), one stack argument (RET 4), result in EAX
//   return (r & 0xFFFFFF00) | 1;
//
// Callers: vtable slots (0x0064665C, 0x00646814, 0x006597CC, 0x0065982C) and the derived-class Save at 0x00458479 / 0x004587A9 (`push edi ; mov esi,ecx ; call`), which ignore EAX.
// Callee-EAX: 0x0042BDC0 (`push esi ; mov esi,ecx ; mov eax,[esi] ; push 4 ; lea ecx,[esp+0xC] ; push ecx ; mov ecx,esi ; call [eax+0x10] ; mov eax,esi ; pop esi ; ret 4`) writes
// all of EAX (= its this = the stream pointer) on its only path, so a plain call is exact: EAX bits 8..31 after `mov al,1` are the stream pointer's, bits 0..7 = 1.
// Verified in the function lab (tests/lab/ZMovementBase_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBase_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x0C);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
