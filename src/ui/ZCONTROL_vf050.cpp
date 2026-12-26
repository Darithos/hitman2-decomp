// ZCONTROL vtable slot 50 -- 0x004BF660 -- twin of vf048 with the base setter 0x0043D210: tell the owner object to take this control out of its focus, call the
// base setter and update bit 0 of this->0x6C.
//
//   uint32_t __thiscall ZCONTROL_vf050(ZCONTROL* this, bool flag);              // RET 4; EAX = the result of 0x0043D210 (see below)
//
// Only the LOW BYTE of the stack argument is tested (`mov al,[esp+4]; test al,al`).
// flag != 0:    if (this.vf170() != 0)                     slot 170 (0x2A8/4): full EAX tested
//                   this.vf170()->vf182(this, 1);          slot 170 is called a SECOND time and ITS result is the `this` of the vf182 call (slot 182 = 0x2D8/4;
//                                                          stack args: (this, 1))
//               r = 0x0043D210(this, 1);                   (__thiscall, RET 4: loads ecx = [this+8] and jumps to 0x005BC180; it writes EAX itself, so EAX is the
//                                                          callee's whole result on every path)
//               this->0x6C &= 0xFFFFFFFE;                  return r;
// flag == 0:    r = 0x0043D210(this, 0);   this->0x6C |= 1;   return r;
// ECX is still `this` at both 0x0043D210 calls. EAX at the RET is the 0x0043D210 result untouched by the read-modify-write of 0x6C.
// Verified in the function lab (tests/lab/ZCONTROL_vf050.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf050(void* self, void* /*edx*/, uint32_t flag) {
    if ((flag & 0xFFu) != 0u) {
        if (h2::vcall<uint32_t>(self, 170) != 0u) {
            void* const owner = h2::vcall<void*>(self, 170);
            h2::vcall<uint32_t>(owner, 182, static_cast<const void*>(self), 1u);
        }
        const uint32_t r = h2::callThis<uint32_t>(0x0043D210, self, 1u);
        wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) & 0xFFFFFFFEu);
        return r;
    }
    const uint32_t r = h2::callThis<uint32_t>(0x0043D210, self, 0u);
    wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) | 1u);
    return r;
}

} // namespace h2::impl
