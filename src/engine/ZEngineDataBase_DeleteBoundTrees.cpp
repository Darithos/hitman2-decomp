// ZEngineDataBase::DeleteBoundTrees -- 0x00420070 -- free the bound-tree buffer at this+0xAE8 and clear it and the count at this+0xAE4.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteBoundTrees(ZEngineDataBase* this);                  // RET; callers can read EAX (see below)
//
// p = this->0xAE8;  if (p) { free(p) [0x004029D0, __cdecl, 1 arg];  this->0xAE8 = 0; }   this->0xAE4 = 0;
// EAX at the ret: the result of the 0x004029D0 call when p != 0; when p == 0 it is the loaded value, i.e. 0 (EAX = p was tested and found zero).
// Verified in the function lab (tests/lab/ZEngineDataBase_DeleteBoundTrees.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_DeleteBoundTrees(void* self, void* /*edx*/) {
    uint32_t eax = rd<uint32_t>(self, 0xAE8);
    if (eax != 0) {
        eax = h2::callCdecl<uint32_t>(0x004029D0, eax);
        wr<uint32_t>(self, 0xAE8, 0u);
    }
    wr<uint32_t>(self, 0xAE4, 0u);
    return eax;
}

} // namespace h2::impl
