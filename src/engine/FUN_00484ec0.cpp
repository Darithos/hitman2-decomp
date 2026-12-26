// FUN_00484ec0 -- 0x00484EC0 -- write the object id stored at this+8 to a stream: look the id up through the engine object, then 0x0042BDC0(stream, value).
//
//   uint32_t __thiscall FUN_00484ec0(void* this, void* stream);          // RET 4 (vtable-only: referenced from the vtables 0x0064B378 / 0x0064B3D0 / 0x0064B428, no direct caller)
//
//   v   = [this+8] ;                                                     // read FIRST (before the global)
//   eng = [[g_pSysInterface 0x006A8C64] + 0x98] ;
//   r   = 0x00424310(eng, v) ;                                           // __thiscall, RET 4 (jmp 0x004283E0 after `mov ecx,[ecx+4]`)
//   return 0x0042BDC0(stream, r) ;                                       // __thiscall, RET 4: `ecx = [esp+4]` (the stream argument), the result is the callee's EAX
//
// Callee-EAX: 0x00424310 -> 0x004283E0 writes EAX first (`mov eax,[esp+4]`) and every path of its tail 0x00428370 ends in a full EAX write; 0x0042BDC0 ends `mov eax,esi ; pop esi ; ret 4`.
// No preload thunk needed (neither callee returns the caller's EAX).
// Verified in the function lab (tests/lab/FUN_00484ec0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00484ec0(void* self, void* /*edx*/, void* stream) {
    const uint32_t v = h2::rd<uint32_t>(self, 8);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, eng, v);
    return h2::callThis<uint32_t>(0x0042BDC0, stream, r);
}

} // namespace h2::impl
