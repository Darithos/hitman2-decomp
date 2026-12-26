// CCLIPPLANES_GetClipPlanes -- 0x0042FE70 -- CCLIPPLANES::GetClipPlanes(float* out): copy the active clip planes into the caller's array (4 dwords per plane) and return their count.
//
//   uint32_t __thiscall CCLIPPLANES_GetClipPlanes(void* this, uint32_t* out);   // RET 4; EAX = [this+4] (the active plane count, re-read at the exit)
//
//   n = [this+4];                                     // m_lNrActiveClipPlanes is at +4 here (the Init at 0x0042FD70 stores it at +0)
//   if (n != 0) do { idx = [this + 8 + 4*i];          // the index table of the active planes starts at this+8
//                    out[4*i+0] = [this + idx*16 + 0x38]; out[4*i+1] = [this + idx*16 + 0x3C];
//                    out[4*i+2] = [this + (idx+4)*16];    out[4*i+3] = [this + idx*16 + 0x44];   // the plane table is accessed with the shift-by-4 index
//                  } while (++i != [this+4]);         // the count is re-read from memory each pass (`mov edi,[ecx+4] ; cmp esi,edi ; jnz`)
//   return [this+4];                                   // EAX read again at the exit
//
// The index [this+8+4*i] is re-read before each of the four stores (the original does `mov edi,[eax]` four times). Convention from the asm: ECX read first, one stack argument, `ret 4`.
// Verified in the function lab (tests/lab/CCLIPPLANES_GetClipPlanes.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CCLIPPLANES_GetClipPlanes(void* self, void* /*edx*/, uint32_t* out) {
    uint32_t i = 0;
    if (h2::rd<uint32_t>(self, 4) != 0u) {
        uint32_t* o = out;
        uintptr_t p = 8;                                                           // eax = this + 8 + 4*i, as an offset
        do {
            h2::wr<uint32_t>(o, 0x0, h2::rd<uint32_t>(self, (h2::rd<uint32_t>(self, p) << 4) + 0x38));
            h2::wr<uint32_t>(o, 0x4, h2::rd<uint32_t>(self, (h2::rd<uint32_t>(self, p) << 4) + 0x3C));
            h2::wr<uint32_t>(o, 0x8, h2::rd<uint32_t>(self, ((h2::rd<uint32_t>(self, p) + 4u) << 4)));
            h2::wr<uint32_t>(o, 0xC, h2::rd<uint32_t>(self, (h2::rd<uint32_t>(self, p) << 4) + 0x44));
            const uint32_t n = h2::rd<uint32_t>(self, 4);
            o += 4;
            ++i;
            p += 4;
            if (i == n) break;
        } while (true);
    }
    return h2::rd<uint32_t>(self, 4);
}

} // namespace h2::impl
