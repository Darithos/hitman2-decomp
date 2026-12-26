// FUN_005646a0 -- 0x005646A0 -- boid_if.cpp (module guess, census r1225): a script-interface handler: clears the dword at +0x12F of the object at this+0x14 and
// returns that object pointer; its stack argument is not read.
//
//   uint32_t __thiscall FUN_005646a0(void* this, uint32_t unused);   // RET 4; ECX read first; EAX = [this+0x14] (the object pointer, all 32 bits)
//
//   p = [this+0x14]; [p+0x12F] = 0; return p;
//
// Referenced only by a pointer immediate in tracked code (0x00564463, a handler registration); no direct caller. Convention from the bytes: ECX read before
// written, RET 4. Size 16 (capstone: 0x005646A0..0x005646AF, ends in `ret 4`). Verified in the function lab (tests/lab/FUN_005646a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005646a0(void* self, void* /*edx*/, uint32_t /*unused*/) {
    void* p = h2::rdp(self, 0x14);
    h2::wr<uint32_t>(p, 0x12F, 0u);
    return (uint32_t)(uintptr_t)p;
}

} // namespace h2::impl
