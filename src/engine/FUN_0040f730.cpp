// FUN_0040f730 -- 0x0040F730 -- find the table record of a packed resource file that contains the file position `pos` and return the position translated through that record (zgroup.cpp, resource
// archive reader). The records are 0x28 bytes apart starting at file offset `offset`; each holds a non-zero marker dword at +0 and, at +0xC, three dwords (start, length, mapped).
//
//   uint32_t __stdcall FUN_0040f730(FILE* file, uint32_t offset, uint32_t pos);       // RET 12; no ECX / EDX input (a free function; ECX is only pushed as a scratch slot)
//
//   for (;; offset += 0x28) {
//       0x005A1BBC(file, offset, 0);                  // the CRT fseek (__cdecl, RET 0, caller `add esp,0x1C` for both calls of the round)
//       0x005A1AD4(&v0, 1, 4, file);                  // the CRT fread (__cdecl): v0 = marker dword (the original reads it into the argument slot [esp+0xC+..], 4 bytes)
//       if (v0 == 0) return 0;
//       0x005A1BBC(file, offset + 0xC, 0);
//       fread(&start, 1, 4, file); fread(&length, 1, 4, file); fread(&mapped, 1, 4, file);       // three 4-byte stack slots
//       if (pos < start) continue;                    // unsigned `jc`
//       if (pos < start + length) return mapped - start + pos;       // unsigned `jc`, wrapping add
//   }
//
// EAX AT THE RET: a full EAX, 0 (`xor eax,eax`) or `mapped - start + pos`. Both CRT calls are mocked by address in the lab (the real file functions never run). The original reuses its own
// argument slots as read buffers (fread output = 4-byte slots at [S+4], [S+8], [S+0xC] and a saved-ECX slot at [S-4]); the reimplementation uses four 4-byte locals (the callee may write 4 bytes into
// each: rule R2 satisfied). The original frees the first call's three pushes only together with the fread's (`add esp,0x1C`): the stack balance at the calls is the same.
// Convention from the asm: the first instruction pushes ECX (a scratch slot) and nothing reads ECX / EDX before writing it; `RET 0xC` with three stack arguments, so a stdcall free function.
// Size 158. Verified in the function lab (tests/lab/FUN_0040f730.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f730(void* /*ecx*/, void* /*edx*/, void* file, uint32_t offset, uint32_t pos) {
    for (;; offset += 0x28u) {
        uint32_t marker, start, length, mapped;
        h2::callCdecl<uint32_t>(0x005A1BBC, file, offset, 0u);                         // fseek(file, offset, 0)
        h2::callCdecl<uint32_t>(0x005A1AD4, &marker, 1u, 4u, file);                    // fread(&marker, 1, 4, file)
        if (marker == 0u) return 0u;
        h2::callCdecl<uint32_t>(0x005A1BBC, file, offset + 0xCu, 0u);                  // fseek(file, offset + 0xC, 0)
        h2::callCdecl<uint32_t>(0x005A1AD4, &start, 1u, 4u, file);
        h2::callCdecl<uint32_t>(0x005A1AD4, &length, 1u, 4u, file);
        h2::callCdecl<uint32_t>(0x005A1AD4, &mapped, 1u, 4u, file);
        if (pos < start) continue;
        if (pos < start + length) return mapped - start + pos;
    }
}

} // namespace h2::impl
