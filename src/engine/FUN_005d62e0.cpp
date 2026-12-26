// FUN_005d62e0 -- 0x005D62E0 -- SDL script engine string/array constructor-allocate: set up the 3-pointer buffer {begin, cur, end} at this for a1 bytes.
//
//   uint32_t __thiscall FUN_005d62e0(void* this, uint32_t a1 /*byte count*/);   // RET 4; callers e.g. 0x005DC1B7 (FUN_005dc180), 0x005D4E4C (FUN_005d4e00): `mov ecx,edi / lea ecx,[esp+..]; push n; call`
//
//   if (a1 > 0xFFFFFFFE) return /* the CALLER's EAX, never written */;    // `cmp edi,-2 ; ja` straight to the epilogue: [this] untouched
//   if (a1 == 0) { [this] = 0; [this+4] = 0; [this+8] = 0; return 0; }      // EAX = 0 (`xor eax,eax ... mov eax,edi`)
//   p = 0x005C9380(this /*ECX, ignored by the callee*/, a1) ;               // __thiscall-looking call to an allocator that takes ONE stack argument (RET 4) and ignores ECX
//   [this] = p ; [this+4] = p ; [this+8] = p + a1 ;  return p + a1 ;        // EAX = p + a1 (`add eax,edi`)
//
// R1: the a1 == 0xFFFFFFFF path never writes EAX: the second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX) and is returned there.
// Callee-EAX (0x005C9380): it writes EAX at its very first instruction (`mov eax,[0x6643CC]`) and the result is then re-computed by `add eax,edi`, so nothing of the caller's EAX reaches the result.
// Verified in the function lab (tests/lab/FUN_005d62e0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d62e0(void* self, uint32_t entryEax, uint32_t a1) {
    if (a1 > 0xFFFFFFFEu) return entryEax;
    if (a1 == 0u) {
        h2::wr<uint32_t>(self, 0, 0u);
        h2::wr<uint32_t>(self, 4, 0u);
        h2::wr<uint32_t>(self, 8, 0u);
        return 0u;
    }
    const uint32_t p = h2::callThis<uint32_t>(0x005C9380, self, a1);
    h2::wr<uint32_t>(self, 0, p);
    h2::wr<uint32_t>(self, 4, p);
    const uint32_t e = p + a1;
    h2::wr<uint32_t>(self, 8, e);
    return e;
}

} // namespace h2::impl
