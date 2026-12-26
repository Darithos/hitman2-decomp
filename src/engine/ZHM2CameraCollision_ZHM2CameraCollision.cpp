// ZHM2CameraCollision_ZHM2CameraCollision -- 0x004EAEF0 -- (hm2basecamera.cpp; constructor of the camera collision helper, embedded in the base camera) initialise five sub-objects, zero the first
// 0x23A bytes and set the collision defaults. Returns this.
//
//   uint32_t __thiscall ZHM2CameraCollision_ZHM2CameraCollision(void* this);      // plain RET, no stack argument; EAX = this
//
//   for (i = 0; i < 5; ++i) 0x005C5CC0(this + 0x72*i);     // __thiscall, no stack argument, RET; result ignored
//   this[0x24F] = 0 (dword);
//   memset(this, 0, 0x238) (`rep stosd`, 0x8E dwords) ; this[0x238] = 0 (`stosw`, 2 bytes);     // overwrites what the five constructor calls wrote
//   this[0x23A] = 0 (dword); this[0x23F] = 0x41700000; this[0x243] = 0; this[0x247] = 0; this[0x23E] = 0 (byte); this[0x24B] = 0x7E967699;
//   if (this+0x24F != <address of the compiler's saved-ECX stack slot>) this[0x24F] = 0;       // `cmp edx,eax ; ... ; jz`: an elided-check artefact. this+0x24F equals that stack slot only for a
//                                                                                              // `this` living on the stack at that exact address; this[0x24F] is already 0 from the first store,
//                                                                                              // so the store is redundant either way and is written unconditionally
//   return this;
//
// pad 004EAEFD(3 bytes, skipped): `lea ecx,[ecx]` alignment filler before the loop head. The `rep stosd` / `stosw` string ops are written as a dword loop and a 16-bit store.
// Convention: ECX read first, plain RET, no stack argument (a constructor reached through vtables / new). Verified in the function lab (tests/lab/ZHM2CameraCollision_ZHM2CameraCollision.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2CameraCollision_ZHM2CameraCollision(void* self, void* /*edx*/) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    for (int i = 0; i < 5; ++i) h2::callThis<uint32_t>(0x005C5CC0, base + 0x72 * i);
    h2::wr<uint32_t>(self, 0x24F, 0u);
    for (uint32_t off = 0; off < 0x238u; off += 4u) h2::wr<uint32_t>(self, off, 0u);
    h2::wr<uint16_t>(self, 0x238, 0u);
    h2::wr<uint32_t>(self, 0x23A, 0u);
    h2::wr<uint32_t>(self, 0x23F, 0x41700000u);
    h2::wr<uint32_t>(self, 0x243, 0u);
    h2::wr<uint32_t>(self, 0x247, 0u);
    h2::wr<uint8_t>(self, 0x23E, 0u);
    h2::wr<uint32_t>(self, 0x24B, 0x7E967699u);
    h2::wr<uint32_t>(self, 0x24F, 0u);
    return reinterpret_cast<uint32_t>(self);
}

} // namespace h2::impl
