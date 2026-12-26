// FUN_00429510 -- 0x00429510 -- geombuffer.cpp: allocate two blocks (0x3FC0 and 0x3FC bytes), clear this+0x59 and fill the second block with the 16-bit identity table 0, 1, ..., 0x1FD.
//
//   uint32_t __thiscall FUN_00429510(void* this);   // plain RET, no stack argument; EAX = 0x1FE (the loop counter, `xor eax,eax ... inc eax`, 32-bit; exits when AX == 0x1FE)
//
//   [this+0x59] = 0;                                // dword store (fields sit at odd offsets, the object is packed)
//   [this+0x51] = 0x004DFA10(0x3FC0);               // __cdecl, one argument (`push ; call ; ... add esp,8` after both calls), result = the pointer, stored in full
//   [this+0x55] = 0x004DFA10(0x3FC);
//   for (i = 0; i != 0x1FE; ++i) *(uint16_t*)([this+0x55] + 2*i) = i;       // [this+0x55] is RE-READ in every iteration (`mov edx,[esi+0x55]`)
//   return 0x1FE;
//
// Alignment filler INSIDE the size (rule h): `nop` at 0x0042953B (1 byte) and `lea esp,[esp]` at 0x0042953C (4 bytes), executed once in front of the loop (pad 0x0042953B(5 bytes, executed in
// the original; not reproduced here). Callee EAX: 0x004DFA10 returns a pointer on every path (vcall result or the tail jump to 0x005A0D7B, both full writes) and is mocked.
// Verified in the function lab (tests/lab/FUN_00429510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429510(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x59, 0u);
    h2::wr<uint32_t>(self, 0x51, h2::callCdecl<uint32_t>(0x004DFA10, 0x3FC0u));
    h2::wr<uint32_t>(self, 0x55, h2::callCdecl<uint32_t>(0x004DFA10, 0x3FCu));
    uint32_t i = 0;
    do {
        uint8_t* const tab = static_cast<uint8_t*>(h2::rdp(self, 0x55));
        h2::wr<uint16_t>(tab, 2u * i, static_cast<uint16_t>(i));
        ++i;
    } while (static_cast<uint16_t>(i) != 0x1FE);
    return i;
}

} // namespace h2::impl
