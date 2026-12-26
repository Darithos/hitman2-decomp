// FUN_005b0f00 -- 0x005B0F00 -- CCom family slot: look up a record through vtable slot 44 (+0xB0) and copy its payload out. Vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270 (data references only).
//
//   uint32_t __thiscall FUN_005b0f00(void* this, void* dst, uint32_t a2, uint32_t a3);     // RET 0xC
//
//   p = this->vf44(a2, a3);                       // call [vt+0xB0], two stack arguments (targets 0x005B1790 / 0x005B1EC0: RET 8); the result is tested in full (test eax,eax)
//   if (p == 0) return 0;                         // EAX is exactly 0 on this path
//   n   = p->[8];                                 // payload size, read BEFORE the copy
//   src = p + p->[0] + 0xC;                       // lea esi,[edx+eax+0xC]
//   rep movsd (n >> 2 dwords) ; rep movsb (n & 3 bytes) from src to dst, forward, exactly as the original (an overlapping dst behaves the same)
//   return p->[8];                                // `mov eax,[eax+8]` RE-READS the size after the copy (dst may overlap the record)
//
// The original writes no EAX between the call and the test: the result of slot 44 is the pointer p, which it dereferences, so only full-EAX values matter. The copy runs through the
// same string instructions in an __asm block (the compiler could turn a C loop into a memcpy call with different overlap behaviour); ESI/EDI are saved by the compiler.
// Verified in the function lab (tests/lab/FUN_005b0f00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov esi,src ; mov edi,dst ; mov ecx,n ; mov edx,ecx ; shr ecx,2 ; rep movsd ; mov ecx,edx ; and ecx,3 ; rep movsb
void CopyRep(void* dst, const void* src, uint32_t n) {
    __asm {
        mov  esi, src
        mov  edi, dst
        mov  ecx, n
        mov  edx, ecx
        shr  ecx, 2
        rep  movsd
        mov  ecx, edx
        and  ecx, 3
        rep  movsb
    }
}
} // namespace

uint32_t __fastcall FUN_005b0f00(void* self, void* /*edx*/, void* dst, uint32_t a2, uint32_t a3) {
    void* const p = PP(h2::vcall<uint32_t>(self, 44, a2, a3));
    if (p == nullptr) return 0u;
    const uint32_t n = h2::rd<uint32_t>(p, 8);
    const uint32_t src = P(p) + h2::rd<uint32_t>(p, 0) + 0xCu;
    CopyRep(dst, PP(src), n);
    return h2::rd<uint32_t>(p, 8);
}

} // namespace h2::impl
