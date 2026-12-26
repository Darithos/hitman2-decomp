// CCLIPPLANES_Init -- 0x0042FD70 -- CCLIPPLANES::Init(): clear the active-clip-plane count and the 13-dword plane array.
//
//   uint32_t __thiscall CCLIPPLANES_Init(void* this);               // plain RET, no stack argument; EAX = 0 (the `xor eax,eax` before the fill is never overwritten)
//
//   this->m_lNrActiveClipPlanes (+0x00) = 0;
//   memset(this + 4, 0, 0x34);                                      // `mov ecx,13 ; lea edi,[edx+4] ; rep stosd` with EAX = 0: dwords +0x04 .. +0x37
//   return 0;
//
// Caller: SetCam6ClipPlanes (0x00431066: `lea edi,[esi+0x74] ; mov ecx,edi ; call`), the result is overwritten right after. PS2 twin (CCLIPPLANES::Init, zcamera.cpp) returns the
// memset pointer instead: not the PC EAX, the PC asm wins. EDI is saved and restored by the original (callee-saved: the compiler does the same for the fill here).
// Verified in the function lab (tests/lab/CCLIPPLANES_Init.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCLIPPLANES_Init(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    std::memset(static_cast<uint8_t*>(self) + 4, 0, 0x34);
    return 0u;
}

} // namespace h2::impl
