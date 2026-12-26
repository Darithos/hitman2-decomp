// ZItemTemplateWeapon vtable slot 6 -- 0x004754E0 -- load the weapon template: base part, then four values from the ZLoadGame into the template.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf006(ZItemTemplateWeapon* this, ZLoadGame* load);    // RET 4
//
// 0x00472C40.thiscall(this, load);                        // ZItemTemplate_vf006 (base part)
// load.0x0042BEE0(this + 0xF3);  load.0x0042BEA0(this + 0x117);          // operator>>(float*)
// load.0x0042BDE0(this + 0x123);  r = load.0x0042BDE0(this + 0x127);     // operator>>(int*)   (pointer arguments: addresses inside this)
// EAX AT THE RET: only AL is written (mov al,1): EAX = (r & 0xFFFFFF00) | 1 where r is the result of the last 0x0042BDE0 call (upper 24 bits are that result's).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf006(void* self, void* /*edx*/, void* load) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00472C40, self, load);
    h2::callThis<uint32_t>(0x0042BEE0, load, base + 0xF3);
    h2::callThis<uint32_t>(0x0042BEA0, load, base + 0x117);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x123);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x127);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
