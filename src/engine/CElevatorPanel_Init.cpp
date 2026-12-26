// CElevatorPanel::Init -- 0x004D31A0 -- read the panel's fields from a script-variable stream (elevator.cpp).
//
//   uint32_t __thiscall CElevatorPanel_Init(CElevatorPanel* this, uint32_t unused, ZVarStream* in);   // RET 8; EAX = the last 0x005C1430 result in full
//
//   Rd32(s) = 0x005C1430(s)   read a dword from the stream, __thiscall, RET 0, every path ends `mov eax,edx` (4 RETs, read from its asm): EAX is fully written
//   Rd16(s) = 0x005C1530(s)   read a word, __thiscall, RET 0, only AX written (`mov ax,dx`); the original stores AX into a word field
//   a = Rd32(in);  this+0x76 = 0x00424330([g_pSysInterface+0x98], a);   (0x00424330: `mov ecx,[ecx+4] ; jmp 0x00428470`, one stack argument, RET 4 via the jump target)
//   this+0xA6 = Rd32(in);  (word) this+0xAA = Rd16(in);  this+0x72 = Rd32(in);
//   return this+0x72's value (the EAX of the last Rd32 call, untouched by the store).
// The first stack argument (arg1) is never read. g_pSysInterface (0x006A8C64) is read once, after the first Rd32, and the engine object at +0x98 is read right then.
// Verified in the function lab (tests/lab/CElevatorPanel_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CElevatorPanel_Init(void* self, void* /*edx*/, uint32_t /*arg1*/, void* in) {
    const uint32_t a = h2::callThis<uint32_t>(0x005C1430, in);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x00424330, eng, a));
    wr<uint32_t>(self, 0xA6, h2::callThis<uint32_t>(0x005C1430, in));
    wr<uint16_t>(self, 0xAA, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, in)));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, in);
    wr<uint32_t>(self, 0x72, r);
    return r;
}

} // namespace h2::impl
