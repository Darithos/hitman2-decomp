// FUN_005b5580 -- 0x005B5580 -- iozip.cpp (module guess): look a file name up in the archive (0x005B50E0) and return the dword at +0x12 of the
// 0x1C-byte record it fills, or -1 when it is not found. A virtual method (the table at 0x0065F418 holds it; no direct caller), census r1225
// (no Ghidra function).
//
//   uint32_t __thiscall FUN_005b5580(void* this, const char* name);   // RET 4. ECX is not read here but handed on unchanged to 0x005B50E0,
//                                                                     // which reads it first (`mov ebx,ecx`): a thiscall, not the guessed stdcall
//   char rec[0x1C] ;                                                  // the original's whole frame (`sub esp,0x1c`)
//   if (0x005B50E0(this, name, rec, 0) & 0xFF) return *(uint32_t*)(rec + 0x12) ;   // __thiscall, RET 12; only AL is tested
//   return 0xFFFFFFFF ;
// 0x005B50E0 copies 0x1A bytes (6 dwords + a word, `rep movsd ; movsw`) into rec on its central-directory path, which covers +0x12..+0x15;
// its other success path hands rec to slot 2 of the object [this+0x6A] (not followed).
// EAX AT THE RET: the unaligned dword rec+0x12, or -1 (`or eax,-1`): all 32 bits on both paths.
// Verified in the function lab (tests/lab/FUN_005b5580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b5580(void* self, void* /*edx*/, const char* name) {
    uint8_t rec[0x1C];
    if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x005B50E0, self, name, static_cast<void*>(rec), 0u)) != 0) return h2::rd<uint32_t>(rec, 0x12);
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
