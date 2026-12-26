// ZMusic::Init -- 0x004A3460 -- vtable method (vtable reference at 0x0064DC78): read one dword from the stream (the SECOND stack argument) with 0x005C1430 and return it.
//
//   uint32_t __thiscall ZMusic_Init(void* this, uint32_t geom, uint32_t stream);   // RET 8; EAX = the callee's result; neither `this` (ECX is overwritten) nor `geom` is used
//
//   mov ecx,[esp+8] ; call 0x005C1430 ; ret 8
//   return 0x005C1430(stream);        // thiscall on the STREAM object (ECX = stream, no stack argument, plain RET); the result is left in EAX untouched
// Callee-EAX: 0x005C1430 writes all of EAX on every path (each `ret` follows `mov eax,edx`), so a plain call returns the faithful EAX. ECX = this is never read (written first).
// Only a vtable reference (no direct caller). Verified in the function lab (tests/lab/ZMusic_Init.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusic_Init(void* /*self*/, void* /*edx*/, uint32_t /*geom*/, void* stream) {
    return h2::callThis<uint32_t>(0x005C1430, stream);
}

} // namespace h2::impl
