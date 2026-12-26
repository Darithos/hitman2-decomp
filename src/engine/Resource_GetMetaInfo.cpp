// Resource_GetMetaInfo -- 0x0042A7B0 -- address of the optional meta-info string that follows a resource's name: the first byte of the record is a flag set.
//
//   const char* __thiscall Resource_GetMetaInfo(void* this);        // plain RET, no stack argument (callers: `mov ecx,obj ; call`, ShowText 0x00495AC5 / 0x00496875 / 0x004A8455, SetLocaleFolder 0x0052EF56,
//                                                                    // FUN_0057BF20 0x0057C1E0 / 0x0057C1EB, 0x0057C6DA); EAX = a pointer or 0
//
//   e = [this] ;  f = *(uint8_t*)e ;
//   if (!(f & 2)) return 0 ;                           // `xor eax,eax` : EAX exactly 0
//   k = 1 ;
//   if (f & 1) k = strlen(e + 1) + 2 ;                  // `repne scasb` from e+1 with ECX = -1: ECX ends as -(strlen+1)-1, `not ecx ; inc ecx` = strlen(e+1) + 2 ... see below
//   return e + k ;                                      // `lea eax,[edx+ecx]`
//
// With the flag bit 0 set, the scan starts at e+1 and runs through the NUL: it examines strlen(e+1)+1 bytes, ECX = ~(-1 - (strlen+1)) + 1 = strlen(e+1) + 2, so the result points one byte past the
// NUL that ends the string at e+1 (EDI is saved/restored by the original; the direction flag is clear in the game). Without bit 0 the result is e + 1.
// Verified in the function lab (tests/lab/Resource_GetMetaInfo.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall Resource_GetMetaInfo(void* self, void* /*edx*/) {
    const uint32_t e = h2::rd<uint32_t>(self, 0);
    const uint8_t* const rec = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(e));
    const uint8_t f = rec[0];
    if ((f & 2u) == 0u) return 0u;
    uint32_t k = 1u;
    if (f & 1u) {
        uint32_t n = 1u;                                // bytes examined by `repne scasb`, the NUL included
        while (rec[n] != 0u) ++n;                       // starts at e+1
        k = n + 1u;
    }
    return e + k;
}

} // namespace h2::impl
