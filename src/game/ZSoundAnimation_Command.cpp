// ZSoundAnimation::Command -- 0x004A7720 -- vtable slot 13 (vtable 0x0064D688): if the command id (low word of the first argument) equals the word at this+0x72, store the second
// argument at this+0x74 and call virtual slot 22 with 0x10.
//
//   uint32_t __thiscall ZSoundAnimation_Command(ZSoundAnimation* this, uint32_t id, uint32_t data);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)id == *(uint16_t*)(this+0x72)) { *(uint32_t*)(this+0x74) = data ; this->vf22(0x10) ; }   // call [vt+0x58], one stack argument (ZSoundAnimation's slot 22 = 0x0042C2B0, RET 4)
//   return 0 ;                                                                                       // the virtual call's result is overwritten by `xor eax,eax`
// The PS2 twin names the compared field differently (0x74/0x78 there); the PC asm (0x72 / 0x74) is what is implemented.
// Verified in the function lab (tests/lab/ZSoundAnimation_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundAnimation_Command(void* self, void* /*edx*/, uint32_t id, uint32_t data) {
    if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x72)) {
        h2::wr<uint32_t>(self, 0x74, data);
        h2::vcall<uint32_t>(self, 22, 0x10u);
    }
    return 0u;
}

} // namespace h2::impl
