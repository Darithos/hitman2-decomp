// FUN_0044a850 -- 0x0044A850 -- decode a walk through a 3x3x3 grid (zparticlebox.cpp): `code` packs up to 10 moves, 3 bits each (least significant first); the function replays them from the centre
// cell (1,1,1) and returns the bit mask of the cells visited.
//
//   uint32_t __stdcall FUN_0044a850(uint32_t code);      // RET 4; no ECX / EDX input (a free function; ECX is overwritten before use)
//
//   x = y = z = 1;  edx = 3;  mask = 0;
//   for (n = 0; n != 10; ++n) {
//       m = code & 7;  code >>= 3;
//       switch (m) {   // jump table 0x0044A8F0 (6 entries, `cmp ecx,5 ; ja` skips the table for 6 and 7)
//           case 0: ++x; break;   case 1: --x; break;           // table order: INC EDI, DEC EDI, INC ESI, DEC ESI, INC EBP (+3 to edx), DEC EBP (-3 to edx)
//           case 2: ++y; break;   case 3: --y; break;
//           case 4: ++z; edx += 3; break;   case 5: --z; edx -= 3; break;
//       }
//       if (x > 2 || x < 0 || y > 2 || y < 0 || z > 2 || z < 0) break;               // signed compares; the cell is NOT added when it left the grid
//       mask |= 1 << (3 * (edx + y) + x);                                            // `lea ecx,[edx+esi] ; lea eax,[edi+ecx*2] ; add ecx,eax ; shl eax,cl`; edx tracks 3*z
//   }
//   return mask ? mask : -1;                                                          // `test eax,eax ; jnz ; or eax,-1`
//
// EAX AT THE RET: the full mask or 0xFFFFFFFF. cov_waiver: the `or eax,-1` (0x0044A8E8) cannot run: the first step always stays inside the grid (one move from (1,1,1) changes one coordinate by 1),
// so the mask has a bit set before any exit. The compare at 0x0044A8A5 `jg` for the z / y / x upper bounds are all driven. pad 0x0044A869(7 bytes: `lea esp,[esp]`): executed once, not reproduced
// (a C++ loop has no filler). Convention from the asm: arguments only on the stack, ECX is overwritten (`mov ecx,eax`), `RET 4`.
// Size 159. Verified in the function lab (tests/lab/FUN_0044a850.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0044a850(void* /*ecx*/, void* /*edx*/, uint32_t code) {
    int x = 1, y = 1, z = 1, edx = 3;
    uint32_t mask = 0;
    for (int n = 0; n != 10; ++n) {
        const uint32_t m = code & 7u;
        code >>= 3;
        switch (m) {
            case 0: ++x; break;
            case 1: --x; break;
            case 2: ++y; break;
            case 3: --y; break;
            case 4: ++z; edx += 3; break;
            case 5: --z; edx -= 3; break;
            default: break;
        }
        if (x > 2 || x < 0 || y > 2 || y < 0 || z > 2 || z < 0) break;
        mask |= 1u << ((edx + y) * 3 + x);
    }
    return mask != 0u ? mask : 0xFFFFFFFFu;
}

} // namespace h2::impl
