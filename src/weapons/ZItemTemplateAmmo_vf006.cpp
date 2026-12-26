// ZItemTemplateAmmo vtable slot 6 -- 0x00478A40 -- save/load of the ammo template's two pools through a ZLoadGame stream.
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf006(ZItemTemplateAmmo* this, ZLoadGame* stream);      // RET 4
//
// 1. base-class part: 0x00472C40 (thiscall, ECX = this) with (stream)                      (result ignored)
// 2. stream >> this+0xA0                         = 0x0042BDE0 (thiscall, ECX = stream) with (this+0xA0)   (result ignored)
// 3. stream.vf6(this[+0x98], this[+0x9C] << 2)   = virtual call, slot 6 (+0x18), result ignored      (raw read/write of the projectile pool)
// 4. stream >> this+0xAC                         = 0x0042BDE0 with (this+0xAC)                      (result ignored)
// 5. stream.vf6(this[+0xA4], this[+0xA8] << 2)   = virtual call, slot 6; ITS result is left in EAX
// Returns EAX = (result of the last virtual call & 0xFFFFFF00) | 1  (`mov al,1` after the call: the upper 24 bits are the call's own).
// The pool fields are read right before their call (after the preceding callee returned).
//
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateAmmo_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00472C40, self, stream);
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0xA0));
    {
        const uint32_t count = rd<uint32_t>(self, 0x9C);
        const uint32_t data = rd<uint32_t>(self, 0x98);
        h2::vcall<uint32_t>(stream, 6, data, count << 2);
    }
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<const void*>(me + 0xAC));
    const uint32_t count = rd<uint32_t>(self, 0xA8);
    const uint32_t data = rd<uint32_t>(self, 0xA4);
    const uint32_t r = h2::vcall<uint32_t>(stream, 6, data, count << 2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
