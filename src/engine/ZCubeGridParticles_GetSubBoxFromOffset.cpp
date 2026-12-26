// ZCubeGridParticles_GetSubBoxFromOffset -- 0x00449510 -- (zparticlebox.cpp) walks a tree of 0x7C-byte boxes stored (1-based) in the array at this+0x3C: starting at box `idx`, it consumes
// the three signed offsets (dx, dy, dz) one component per step, in the order dx, dy, dz: a positive component moves to the child index at box+6 (dx) / +0xA (dy) / +0xE (dz), a negative
// one to the child at box+4 / +8 / +0xC (each a 16-bit field), and the component is cleared; when all three are zero the CURRENT BOX ADDRESS is returned. A child index of 0 ends the
// walk with 0, and so does the start index 0.
//
//   uint32_t __thiscall ZCubeGridParticles_GetSubBoxFromOffset(void* this, uint32_t idx, int32_t dx, int32_t dy, int32_t dz);   // RET 0x10; EAX = box pointer (full) or 0
//
// No calls, no globals. Signed compares (`test r,r ; jle / jge`). [this+0x3C] is read once, after the idx == 0 check. The original begins its loop with `lea esp,[esp]`: alignment filler of 7
// bytes at 0x00449529 (executed once on entry, not reproduced: pad 00449529(7 bytes, executed)).
// Verified in the function lab (tests/lab/ZCubeGridParticles_GetSubBoxFromOffset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCubeGridParticles_GetSubBoxFromOffset(void* self, void* /*edx*/, uint32_t idx, int32_t dx, int32_t dy, int32_t dz) {
    if (idx == 0) return 0u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x3C);
    for (;;) {
        const uint32_t box = idx * 0x7Cu + base - 0x7Cu;
        const void* const b = reinterpret_cast<const void*>(static_cast<uintptr_t>(box));
        if (dx > 0) { idx = h2::rd<uint16_t>(b, 0x06); dx = 0; }
        else if (dx < 0) { idx = h2::rd<uint16_t>(b, 0x04); dx = 0; }
        else if (dy > 0) { idx = h2::rd<uint16_t>(b, 0x0A); dy = 0; }
        else if (dy < 0) { idx = h2::rd<uint16_t>(b, 0x08); dy = 0; }
        else if (dz > 0) { idx = h2::rd<uint16_t>(b, 0x0E); dz = 0; }
        else if (dz < 0) { idx = h2::rd<uint16_t>(b, 0x0C); dz = 0; }
        else return box;
        if (idx == 0) return 0u;
    }
}

} // namespace h2::impl
