// FUN_005ba8e0 -- 0x005BA8E0 -- zbasegeom: remove a value from a small array (dwords at this+0, byte count at this+0x1C, parallel byte table at this+0x1D..0x1F).
//
//   uint32_t __thiscall FUN_005ba8e0(void* this, uint32_t key);   // RET 4; ECX read; no direct caller measured
//
//   n = (uint8_t)[this+0x1C]; scan i = 0..n-1 for [this+i*4] == key. Not found: return n (i == n). Found at i: n-1 is stored to [this+0x1C]; if i < n-1 the tail is shifted down
//   (dword [i] = [i+1]; for i < 3 the parallel byte table shifts too: i==0 -> [0x1D]=[0x1E], i==1 -> [0x1E]=[0x1F], i==2 -> [0x1F]=0), the count byte [0x1C] RE-READ each round
//   (the array overlaps it from element 7 on). Returns i (the found/stop index) in EAX.
// Verified in the function lab (tests/lab/FUN_005ba8e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ba8e0(void* self, void* /*edx*/, uint32_t key) {
    const uint32_t n = h2::rd<uint8_t>(self, 0x1C);
    uint32_t i = 0;
    if (n == 0) return 0u;
    while (h2::rd<uint32_t>(self, i * 4u) != key) {
        ++i;
        if (i == n) return i;
    }
    const uint8_t n1 = (uint8_t)(n - 1u);
    h2::wr<uint8_t>(self, 0x1C, n1);
    if (i >= (uint32_t)n1) return i;
    do {
        h2::wr<uint32_t>(self, i * 4u, h2::rd<uint32_t>(self, i * 4u + 4u));
        if (i < 3u) {
            if (i == 2u) h2::wr<uint8_t>(self, 0x1F, 0);
            else h2::wr<uint8_t>(self, i + 0x1Du, h2::rd<uint8_t>(self, i + 0x1Eu));
        }
        ++i;
    } while (i < (uint32_t)h2::rd<uint8_t>(self, 0x1C));
    return i;
}

} // namespace h2::impl
