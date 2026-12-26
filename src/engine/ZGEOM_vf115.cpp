// ZGEOM vtable slot 115 -- 0x0043E880 -- is `typeId` the type id of this object's class or of one of its ancestors?
// 
//   bool __thiscall ZGEOM_vf115(ZGEOM* this, uint32_t typeId);               // RET 4
// 
// Walks the chain of class-info records starting at this->+0x0C, following each record's +0x0C (parent); a record's type id is the dword at +0x23.
//
// Verified in the function lab (tests/lab/ZGEOM_vf115.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZGEOM_vf115(void* self, void* /*edx*/, uint32_t typeId) {
    for (void* cls = rdp(self, 0x0C); cls; cls = rdp(cls, 0x0C))
        if (rd<uint32_t>(cls, 0x23) == typeId) return true;
    return false;
}

} // namespace h2::impl
