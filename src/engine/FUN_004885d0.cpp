// FUN_004885d0 -- 0x004885D0 -- read a dword from a load stream into this+0 (stream >> this): the stream's operator>> gets `this` as its destination pointer. Only caller:
// CActionController_Load (0x00488D54).
//
//   uint32_t __thiscall FUN_004885d0(void* this, void* stream);   // RET 4; EAX = the result of 0x0042BDE0 (the stream pointer, all of EAX)
//
//   push ecx(this) ; mov ecx,[esp+8](stream) ; call 0x0042BDE0 ; ret 4
//   return 0x0042BDE0(stream, this);      // operator>>(ZLoadGame* this = stream, int* dest = this), __thiscall, one stack argument, RET 4
//
// Callee-EAX: 0x0042BDE0 calls the stream's vtable slot 6 and then ends `mov eax,esi`: EAX = the stream, written on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004885d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004885d0(void* self, void* /*edx*/, void* stream) {
    return h2::callThis<uint32_t>(0x0042BDE0, stream, self);
}

} // namespace h2::impl
