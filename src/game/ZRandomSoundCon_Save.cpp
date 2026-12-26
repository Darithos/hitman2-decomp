// ZRandomSoundCon_Save -- 0x004A3980 -- ZRandomSoundCon::Save (soundcontrol.cpp): clears flag 0x40 of this+0x8, then writes the dword at +0x18 of each 0x68-byte record of the array at this+0x7E
// (this+0x76 records) to the save stream with operator<< 0x0042BDC0.
//
//   uint32_t __thiscall ZRandomSoundCon_Save(ZRandomSoundCon* this, ZSaveGame* stream);        // RET 4 (vtable 0x0064DD08 slot 2)
//
//   this[0x08] &= ~0x40;
//   for (i = 0, off = 0; ; ) {                       // do-while after a `count > 0` test (signed)
//       0x0042BDC0(stream, this[0x7E][off + 0x18]);  // __thiscall, ECX = stream, one stack argument (RET 4); array pointer re-read every iteration
//       count = this[0x76];  ++i;  off += 0x68;      // count re-read after every call (a mock / the callee may change it)
//       if (!(i < count)) break;
//   }
//   return (count & 0xFFFFFF00) | 1;                  // `mov al,1`: EAX = the LAST read of this+0x76 (the callee's result is overwritten by that re-read, also on the count <= 0 path),
//                                                     // bits 8..31 of it; returned as a full uint32_t
// pad 004A399E (`mov edi,edi`, 2 bytes, executed on the fall-through into the loop) is not reproduced.
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZRandomSoundCon_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRandomSoundCon_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08);
    int32_t count = h2::rd<int32_t>(self, 0x76);
    h2::wr<uint32_t>(self, 0x08, flags & 0xFFFFFFBFu);
    if (count > 0) {
        int32_t i = 0;
        uint32_t off = 0;
        do {
            const void* const arr = h2::rdp(self, 0x7E);
            const uint32_t v = h2::rd<uint32_t>(arr, off + 0x18);
            h2::callThis<uint32_t>(0x0042BDC0, stream, v);
            count = h2::rd<int32_t>(self, 0x76);
            ++i;
            off += 0x68;
        } while (i < count);
    }
    return (static_cast<uint32_t>(count) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
