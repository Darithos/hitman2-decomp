// ZBaseGeom::Name -- 0x005BDED0 -- the class name string of this geom's type record, or a default string.
//
//   const char* __thiscall ZBaseGeom::Name(ZBaseGeom* this);    // plain RET, no stack argument; EAX = the string pointer (all of EAX, every path writes it)
//
//   rec = this[0x54];
//   if (rec != null && rec[4] != null) return rec[4];           // the name pointer stored in the record
//   return 0x00684A94;                                          // the address of the default string in .data (`mov eax,0x684A94`: an address, not a read)
//
// Callers (0x004265C1 ...) use the returned pointer (`cmp eax,ecx`, string compares). Verified in the function lab (tests/lab/ZBaseGeom_Name.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZBaseGeom_Name(void* self, void* /*edx*/) {
    const void* rec = h2::rdp(self, 0x54);
    if (rec) {
        void* name = h2::rdp(rec, 0x04);
        if (name) return name;
    }
    return h2::gaddr(0x00684A94);
}

} // namespace h2::impl
