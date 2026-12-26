// ZWINDOWS_vf190 -- 0x004BDC70 -- stores the stack argument at this+0x90 and returns it.
//
//   uint32_t __thiscall ZWINDOWS_vf190(void* this, uint32_t v);   // RET 4
//
// EAX at the RET: the whole EAX is written (`mov eax,[esp+4]` ; `mov [ecx+0x90],eax`): the argument v.
// Verified in the function lab (tests/lab/ZWINDOWS_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf190(void* self, void* /*edx*/, uint32_t v) {
    wr<uint32_t>(self, 0x90, v);
    return v;
}

} // namespace h2::impl
