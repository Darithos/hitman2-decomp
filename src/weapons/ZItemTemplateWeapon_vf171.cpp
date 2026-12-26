// ZItemTemplateWeapon::vf171 -- 0x00474E80 -- return the constant 0x006871A4 (the address of a string in the exe's data).
//
//   uint32_t __thiscall ZItemTemplateWeapon_vf171(ZItemTemplateWeapon* this);                 // plain RET, no stack arguments; ECX is not used
//
// EAX AT THE RET: `mov eax,0x006871A4 ; ret`: all of EAX is set to that constant (full 32 bits).
// Verified in the function lab (tests/lab/ZItemTemplateWeapon_vf171.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZItemTemplateWeapon_vf171(void* /*self*/, void* /*edx*/) {
    return 0x006871A4u;
}

} // namespace h2::impl
