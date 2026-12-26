// ZItemTemplate vtable slot 6 -- 0x00472C40 -- load: base-class load, then two reads from the load stream.
//
//   uint32_t __thiscall ZItemTemplate_vf006(ZItemTemplate* this, ZLoadGame* loader);      // RET 4
//
// 1. 0x0043F130 (thiscall, ECX = this) with (loader)                                       (result ignored)
// 2. 0x0042C010 (thiscall, ECX = loader) with (this->0x70)                                 (result ignored; this->0x70 is read just before the call)
// 3. 0x0042BDE0 (thiscall, ECX = loader) with (&slot): reads one dword from the stream into slot
//    slot is the original's own stack ARGUMENT SLOT (it holds `loader` until the call overwrites it): so it is initialised with the loader pointer, and the
//    callee gets a pointer to exactly 4 bytes (the call reads 4 bytes from the stream).
// 4. this->0x5C = slot (read back after the call)
// EAX at the RET: the last call (0x0042BDE0) result keeps bits 8..31, the original then does `mov al,1`: EAX = (result & 0xFFFFFF00) | 1.
//
// Verified in the function lab (tests/lab/ZItemTemplate_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemTemplate_vf006(void* self, void* /*edx*/, void* loader) {
    h2::callThis<uint32_t>(0x0043F130, self, loader);
    h2::callThis<uint32_t>(0x0042C010, loader, rd<uint32_t>(self, 0x70));
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(loader));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, loader, &slot);
    wr<uint32_t>(self, 0x5C, slot);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
