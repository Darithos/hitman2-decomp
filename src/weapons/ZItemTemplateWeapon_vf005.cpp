// ZItemTemplateWeapon vtable slot 5 -- 0x00475490 -- save the weapon template: base part, then four values into the ZSaveGame.
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf005(ZItemTemplateWeapon* this, ZSaveGame* save);    // RET 4
//
// 0x00472C10.thiscall(this, save);                        // ZItemTemplate_vf005 (base part)
// save.0x0042BEC0(this + 0xF3);  save.0x0042BE80(this + 0x117);          // operator<<(float*)  (pointer arguments)
// save.0x0042BDC0(this->0x123);  r = save.0x0042BDC0(this->0x127);       // operator<<(int)  (VALUES, each read right before its call)
// EAX AT THE RET: only AL is written (mov al,1): EAX = (r & 0xFFFFFF00) | 1 where r is the result of the last 0x0042BDC0 call (upper 24 bits are that result's).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplateWeapon_vf005(void* self, void* /*edx*/, void* save) {
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    h2::callThis<uint32_t>(0x00472C10, self, save);
    h2::callThis<uint32_t>(0x0042BEC0, save, base + 0xF3);
    h2::callThis<uint32_t>(0x0042BE80, save, base + 0x117);
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x123));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x127));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
