// ZHITMAN2 vtable slot 372 -- 0x0051F360 -- write the vector (1.0f, 1.0f, 1.0f) through the pointer argument.
//
//   uint32_t __thiscall ZHITMAN2_vf372(ZHITMAN2* this, float* out);      // RET 4; EAX = out (the argument pointer, loaded first and never overwritten)
//
//   mov eax,[esp+4] ; mov ecx,0x3F800000 ; mov [eax],ecx ; mov [eax+4],ecx ; mov [eax+8],ecx ; ret 4
//   out[0] = out[1] = out[2] = 1.0f;   return out;
//
// The three stores are plain dword stores (no x87: the 1.0f bit pattern is written, so a NaN/aliasing of `out` with anything cannot change it). `this` is never read.
// Side effect the C++ cannot show: the original leaves ECX = 0x3F800000 (callers cannot rely on ECX after a call; the hook table saves/restores ECX for functions
// that never write it, this one does write it). EDX is untouched by the original.
// Verified in the function lab (tests/lab/ZHITMAN2_vf372.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ZHITMAN2_vf372(void* /*self*/, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, 0x3F800000u);
    wr<uint32_t>(out, 0x4, 0x3F800000u);
    wr<uint32_t>(out, 0x8, 0x3F800000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
