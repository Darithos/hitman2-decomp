// ZItemTemplate::vf171 -- 0x00472AD0 -- return the constant 0x0068719C (the address of a string in the exe's data).
//
//   uint32_t __thiscall ZItemTemplate_vf171(ZItemTemplate* this);                 // plain RET, no stack arguments; ECX is not used
//
// EAX AT THE RET: `mov eax,0x0068719C ; ret`: all of EAX is set to that constant (full 32 bits).
// Verified in the function lab (tests/lab/ZItemTemplate_vf171.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf171(void* /*self*/, void* /*edx*/) {
    return 0x0068719Cu;
}

} // namespace h2::impl
