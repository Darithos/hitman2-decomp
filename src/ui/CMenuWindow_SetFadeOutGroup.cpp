// CMenuWindow_SetFadeOutGroup -- 0x0054C7C0 -- (mainmenu.cpp) store the fade-out group pointer at this->0x72 and reset the fade value at this->0x76 to 1.0f (0x3F800000).
// Callers (`push group ; mov ecx,esi ; call`): 0x0054F3D8, 0x0055003D, 0x0055011F, 0x0055150F, 0x00531D39, 0x0054FF72, 0x0054FFBC, 0x00557A4E.
//
//   uint32_t __thiscall CMenuWindow_SetFadeOutGroup(void* this, uint32_t group);   // RET 4; EAX = the argument (`mov eax,[esp+4]`, all of EAX)
//
//   this->0x72 = group;  this->0x76 = 0x3F800000;
//   return group;
//
// Verified in the function lab (tests/lab/CMenuWindow_SetFadeOutGroup.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CMenuWindow_SetFadeOutGroup(void* self, void* /*edx*/, uint32_t group) {
    h2::wr<uint32_t>(self, 0x72, group);
    h2::wr<uint32_t>(self, 0x76, 0x3F800000u);
    return group;
}

} // namespace h2::impl
