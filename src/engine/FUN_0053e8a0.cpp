// FUN_0053e8a0 -- 0x0053E8A0 -- colour helper (infodisplay.cpp): darken an ARGB colour: each of the three colour bytes divided by 4, the top (alpha) byte kept.
// Callers: 0x0053DDF8, 0x0053DFA8, 0x0053E158 (`push edx ; mov ecx,esi ; call 0x0053E8A0 ; push eax`).
//
//   uint32_t __thiscall FUN_0053e8a0(void* this, uint32_t color);   // RET 4; ECX is set by the callers but never read by the body; EAX = the result (all of EAX)
//
//   return ((color >> 2) & 0x003F3F3F) | (color & 0xFF000000);
//
// Convention from the asm (`mov ecx,[esp+4]` overwrites ECX before any read; `ret 4`) and the three callers (one stack argument, the result pushed on): __stdcall-like, ECX ignored.
// Verified in the function lab (tests/lab/FUN_0053e8a0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0053e8a0(void* /*ecx*/, void* /*edx*/, uint32_t color) {
    return ((color >> 2) & 0x003F3F3Fu) | (color & 0xFF000000u);
}

} // namespace h2::impl
