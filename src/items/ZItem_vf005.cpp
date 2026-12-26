// ZItem vtable slot 5 -- 0x004735F0 -- save: base-class save, then write nine dwords to the stream through chained operator calls.
//
//   uint32_t __thiscall ZItem_vf005(ZItem* this, ZSaveGame* saver);      // RET 4
//
// 1. 0x0043F0B0 (thiscall, ECX = this) with (saver)                                   (result ignored)
// 2. r = saver << this->0x5C;  r = r << 0x60;  r = r << 0x64;  r = r << 0x68          0x0042BDC0 (thiscall, ECX = previous result, starting with saver); the four
//                                                                                    dwords are all read BEFORE the first call, 0x5C first
// 3. r = 0x0042BFF0(saver, this->0x6C);  r = 0x0042BFF0(r, this->0x70)               fresh ECX = saver; both fields read before the first call
// 4. r = 0x0042C070(saver, this->0x78);  r = 0x0042C070(r, this->0x74)               fresh ECX = saver; both fields read before the first call
// EAX at the RET: the last call (0x0042C070) result keeps bits 8..31, the original then does `mov al,1`: EAX = (result & 0xFFFFFF00) | 1.
//
// Verified in the function lab (tests/lab/ZItem_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf005(void* self, void* /*edx*/, void* saver) {
    h2::callThis<uint32_t>(0x0043F0B0, self, saver);
    {
        const uint32_t v5c = rd<uint32_t>(self, 0x5C);
        const uint32_t v60 = rd<uint32_t>(self, 0x60);
        const uint32_t v64 = rd<uint32_t>(self, 0x64);
        const uint32_t v68 = rd<uint32_t>(self, 0x68);
        void* r = h2::callThis<void*>(0x0042BDC0, saver, v5c);
        r = h2::callThis<void*>(0x0042BDC0, r, v60);
        r = h2::callThis<void*>(0x0042BDC0, r, v64);
        h2::callThis<void*>(0x0042BDC0, r, v68);
    }
    {
        const uint32_t v6c = rd<uint32_t>(self, 0x6C);
        const uint32_t v70 = rd<uint32_t>(self, 0x70);
        void* r = h2::callThis<void*>(0x0042BFF0, saver, v6c);
        h2::callThis<void*>(0x0042BFF0, r, v70);
    }
    const uint32_t v74 = rd<uint32_t>(self, 0x74);
    const uint32_t v78 = rd<uint32_t>(self, 0x78);
    void* const r1 = h2::callThis<void*>(0x0042C070, saver, v78);
    const uint32_t r = h2::callThis<uint32_t>(0x0042C070, r1, v74);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
