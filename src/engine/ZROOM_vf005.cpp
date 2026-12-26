// ZROOM vtable slot 5 -- 0x0044EBF0 -- save: write the group base data and then the room's link fields to the save stream.
//
//   uint32_t __thiscall ZROOM_vf005(ZROOM* this, ZSaveGame* stream);   // RET 4; EAX documented below (NOT a clean 0/1)
//
// r = callThis(0x0043F0B0, this, stream);          // ZGROUP_vf005, RET 4
// if ((r & 0xFF) == 0) return r;                   // the original returns the callee's EAX untouched (only AL is tested)
// callThis(0x0042BDC0, stream, this->0x87);        // ZSaveGame::operator<<(int), RET 4, returns the stream (all six calls below the same way)
// callThis(0x0042BDC0, stream, this->0x8B);
// callThis(0x0042BDC0, stream, this->0xB3);
// if (this->0x97 != 0) { v = this->0x97.vf5();  callThis(0x0042BDC0, stream, v);  stream.vf8(this->0x97 /*re-read*/); }   // vtable slots 0x14/4 = 5 and 0x20/4 = 8
// else callThis(0x0042BDC0, stream, 0);
// r = callThis(0x0042BDC0, stream, this->0x9F);
// return (r & 0xFFFFFF00) | 1;
// EAX at the final RET: `mov al,1` replaces only AL, so bits 8..31 are those left in EAX by the LAST 0x0042BDC0 call (the original is not a clean bool).
// Verified in the function lab (tests/lab/ZROOM_vf005.cpp), full EAX compared on both paths.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t first = h2::callThis<uint32_t>(0x0043F0B0, self, stream);
    if ((first & 0xFFu) == 0) return first;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x87));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x8B));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0xB3));
    void* const child = rdp(self, 0x97);
    if (child != nullptr) {
        const uint32_t v = h2::vcall<uint32_t>(child, 5);
        h2::callThis<uint32_t>(0x0042BDC0, stream, v);
        h2::vcall<uint32_t>(stream, 8, rd<uint32_t>(self, 0x97));
    } else {
        h2::callThis<uint32_t>(0x0042BDC0, stream, 0u);
    }
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x9F));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
