// ZLoadGame::FreeAll() -- 0x0042B7E0 -- free the load buffer (when set) and clear the length field.
//
//   uint32_t __thiscall ZLoadGame_FreeAll(ZLoadGame* this);   // plain RET; EAX = the result of 0x004029D0 when it was called, else 0 (the buffer pointer that was tested)
//
// p = this->0x10;  if (p != 0) r = 0x004029D0(p) [__cdecl, one stack argument];   this->0xC = 0;      // the store comes AFTER the call
// The original is declared void but EAX holds either the call's result or the (zero) pointer it loaded: it is returned here (callers may read it).
// Verified in the function lab (tests/lab/ZLoadGame_FreeAll.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_FreeAll(void* self, void* /*edx*/) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x10);
    if (eax != 0) eax = h2::callCdecl<uint32_t>(0x004029D0, eax);
    h2::wr<uint32_t>(self, 0xC, 0);
    return eax;
}

} // namespace h2::impl
