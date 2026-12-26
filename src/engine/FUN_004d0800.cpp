// FUN_004d0800 -- 0x004D0800 -- (slot 0 of the vtable 0x00652D00 that the constructor 0x004D17CB stores at +0) call 0x004CCDF0 of the embedded base at this + 0x72 with all four arguments, then
// 0x004CD0B0 on the object that [[this + 0x6E] + 8] points at.
//
//   uint32_t __thiscall FUN_004d0800(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 16; EAX = the result of 0x004CD0B0
//
//   0x004CCDF0(this + 0x72, a0, a1, a2, a3);                   // __thiscall, RET 16: the four stack arguments are passed on in the same order (pushed a3, a2, a1, a0)
//   obj = *(void**)(*(uint32_t*)(this + 0x6E) + 8);            // read after the first call
//   return 0x004CD0B0(obj);                                    // __thiscall, no stack argument, plain RET
//
// Callee-EAX: 0x004CD0B0 writes EAX first thing (`mov eax,fs:[0]`), it never returns the caller's EAX; a plain call keeps its result.
// Verified in the function lab (tests/lab/FUN_004d0800.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0800(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004CCDF0, static_cast<uint8_t*>(self) + 0x72, a0, a1, a2, a3);
    const void* const inner = h2::rdp(self, 0x6E);
    const void* const obj = h2::rdp(inner, 8);
    return h2::callThis<uint32_t>(0x004CD0B0, obj);
}

} // namespace h2::impl
