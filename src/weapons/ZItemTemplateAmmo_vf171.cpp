// ZItemTemplateAmmo::vf171 -- 0x004785C0 -- return the constant 0x006871BC (the address of a string in the exe's data).
//
//   uint32_t __thiscall ZItemTemplateAmmo_vf171(ZItemTemplateAmmo* this);                 // plain RET, no stack arguments; ECX is not used
//
// EAX AT THE RET: `mov eax,0x006871BC ; ret`: all of EAX is set to that constant (full 32 bits).
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf171.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZItemTemplateAmmo_vf171(void* /*self*/, void* /*edx*/) {
    return 0x006871BCu;
}

} // namespace h2::impl
