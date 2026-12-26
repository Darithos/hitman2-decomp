// ZPlayer::vf110 -- 0x0045BE50 -- load: base-class load (ZLNKWHANDS), read one optional dword from the stream into this->0xB2E, then reset the flags of two linked objects.
//
//   uint32_t __thiscall ZPlayer_vf110(ZPlayer* this, Stream* stream);                    // RET 4; EAX = the result of the LAST call (0x005BBFA0), see below
//
// Stream = the object with the mode getter 0x005BF8E0 (__thiscall, no args; the mode is AL, only AL is compared) and the record skipper 0x005BF900 (__thiscall, no args).
//   0x00480730(this, stream)                       (ZLNKWHANDS::vf110, __thiscall RET 4)
//   this->0xB2E = 0
//   if ((uint8_t)0x005BF8E0(stream) == 0x0B) 0x005C0460(stream, this+0xB2E, 1)     (__thiscall RET 8: reads 1 dword into the pointer)
//   0x005BF900(stream)                             (result ignored: EAX is overwritten by the calls below)
//   0x005BBFA0([this+8], 0, 1)                     (__thiscall RET 8 = 2 stack args: C order (0, 1); ECX = the dword at this+8 read AFTER the 0x005BF900 call)
//   this.vf17()                                    (vtable offset 0x44, no stack args, result ignored)
//   o = this.vf9()                                 (vtable offset 0x24, no stack args; returns a pointer that is dereferenced next)
//   return 0x005BBFA0([o+8], 0, 1)
//
// EAX AT THE RET: the result of the final 0x005BBFA0. That callee ALWAYS writes EAX (every path passes `mov eax,edi; or eax,ebp` at 0x005BBFFB before its RET 8), so a plain
// call returns exactly what the original returns. The vtable pointer is re-read for each of the two virtual calls (the original re-reads `[esi]`).
// Verified in the function lab (tests/lab/ZPlayer_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x00480730, self, stream);
    wr<uint32_t>(self, 0xB2E, 0u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 0x0Bu)
        h2::callThis<uint32_t>(0x005C0460, stream, static_cast<uint8_t*>(self) + 0xB2E, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0u, 1u);
    h2::vcall<uint32_t>(self, 17);
    const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 9)));
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(o, 8), 0u, 1u);
}

} // namespace h2::impl
