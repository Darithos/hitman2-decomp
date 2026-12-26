// FUN_0059c850 -- 0x0059C850 -- convert a position to grid words and run the 0x0059C9C0 query on it (timeslicing.h).
//
//   uint32_t __thiscall FUN_0059c850(void* this, void* out /*3 words*/, uint32_t a2, uint8_t* flag);      // RET 0xC
//
//   uint8_t buf[8];                                   // the original's frame: `sub esp,8`, 8 bytes of room (the callee writes 3 words)
//   *flag = 1 ;                                       // a3: byte pointer written FIRST
//   FUN_0059c890(this->[0], buf, a2) ;                // __thiscall with ECX = [this], RET 8 (the callee hands ECX on to 0x0059C8E0: it IS a receiver)
//   return FUN_0059c9c0(this->[0] (re-read), out, buf, 0x0A, 1, 0x3F800000) ;     // __thiscall, RET 0x14; its EAX is written in full (`movzx eax,al`)
// Argument order: the pushes are 1.0f, 1, 10, &buf, a1 ; so the C arguments of the second call are (a1, &buf, 10, 1, 1.0f).
// Note: calls.txt says 0x0059C890 "ecx=no", but it forwards ECX to 0x0059C8E0 (`mov eax,ecx` ...), so the receiver is part of the contract.
// Verified in the function lab (tests/lab/FUN_0059c850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c850(void* self, void* /*edx*/, void* a1, uint32_t a2, void* a3) {
    uint8_t buf[8];
    h2::wr<uint8_t>(a3, 0, 1u);
    h2::callThis<uint32_t>(0x0059C890, h2::rdp(self, 0), static_cast<void*>(buf), a2);
    return h2::callThis<uint32_t>(0x0059C9C0, h2::rdp(self, 0), a1, static_cast<void*>(buf), 0x0Au, 1u, 0x3F800000u);
}

} // namespace h2::impl
