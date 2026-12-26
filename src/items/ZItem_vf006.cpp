// ZItem vtable slot 6 -- 0x00473660 -- load: base-class load, then read nine dwords from the stream through chained operator calls.
//
//   uint32_t __thiscall ZItem_vf006(ZItem* this, ZLoadGame* loader);      // RET 4
//
// 1. 0x0043F130 (thiscall, ECX = this) with (loader)                                   (result ignored)
// 2. r = 0x0042BDE0(loader, &slot);  r = 0x0042BDE0(r, this+0x60);  r = 0x0042BDE0(r, this+0x64);  r = 0x0042BDE0(r, this+0x68)      (each reads one dword into *arg)
//    slot is the original's own stack ARGUMENT SLOT (it holds `loader` until the first call overwrites it): initialised with the loader pointer, and the callee gets
//    a pointer to exactly 4 bytes (each call reads 4 bytes from the stream).
// 3. slot, this->0x70 and this->0x6C are read after the four calls (in that order), then this->0x5C = slot; both fields are read before the first call of the group:
//    r = 0x0042C010(loader, this->0x6C);  r = 0x0042C010(r, this->0x70)                 (fresh ECX = loader)
// 4. r = 0x0042BFF0(loader, this->0x78);  r = 0x0042BFF0(r, this->0x74)                  (fresh ECX = loader; both fields read before the first call)
// EAX at the RET: the last call (0x0042BFF0) result keeps bits 8..31, the original then does `mov al,1`: EAX = (result & 0xFFFFFF00) | 1.
//
// Verified in the function lab (tests/lab/ZItem_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf006(void* self, void* /*edx*/, void* loader) {
    h2::callThis<uint32_t>(0x0043F130, self, loader);
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(loader));
    {
        uint8_t* const base = static_cast<uint8_t*>(self);
        void* r = h2::callThis<void*>(0x0042BDE0, loader, &slot);
        r = h2::callThis<void*>(0x0042BDE0, r, base + 0x60);
        r = h2::callThis<void*>(0x0042BDE0, r, base + 0x64);
        h2::callThis<void*>(0x0042BDE0, r, base + 0x68);
    }
    {
        const uint32_t s = slot;
        const uint32_t v70 = rd<uint32_t>(self, 0x70);
        const uint32_t v6c = rd<uint32_t>(self, 0x6C);
        wr<uint32_t>(self, 0x5C, s);
        void* r = h2::callThis<void*>(0x0042C010, loader, v6c);
        h2::callThis<void*>(0x0042C010, r, v70);
    }
    const uint32_t v74 = rd<uint32_t>(self, 0x74);
    const uint32_t v78 = rd<uint32_t>(self, 0x78);
    void* const r1 = h2::callThis<void*>(0x0042BFF0, loader, v78);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BFF0, r1, v74);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
