// FUN_005c1830 -- 0x005C1830 -- dbread.cpp: string hash. Clears two dwords and folds every character of the string into them, each one through a 32-bit rotate-left helper (0x004C3ED0).
//
//   uint32_t __fastcall FUN_005c1830(const char** ecx /*pointer to the string pointer*/, uint32_t* edx /*out1*/, uint32_t* a1 /*out2*/);   // true register convention: ECX AND EDX are inputs, one
//                                                                                                                                        // stack argument, RET 4 (callers: 0x00425090 pushes the 3rd pointer, loads ECX, EDX)
//   s = *ecx ; n = strlen(s) ;                                  // `repne scasb` over the string, then not / dec: n = length, ZF from the `dec`
//   *a1 = 0 ; *out1 = 0 ;                                       // EDI = a1 first, then ESI = out1 (both written with EAX = 0 even when the string is empty)
//   if (n == 0) return 0 ;                                      // EAX = 0 from `xor eax,eax`
//   do { *out1 = rol(*out1 ^ (int8)*s, 8)  = 0x004C3ED0(ecx = *out1 ^ (int8)*s, edx = 8) ;        // [ESI] is re-read for the xor, the call result is stored
//        *a1   = 0x004C3ED0(ecx = *a1 ^ (int8)*s, edx = 9) ;  // [EDI] is re-read; (int8) = movsx, the character is read TWICE (the callee could change it: it does not)
//        ++s ; } while (--n != 0) ;
//   return the LAST result of 0x004C3ED0 ;                      // EAX = the rotate helper's EAX (it writes the full EAX: `mov eax,ecx ; ... rol eax,cl ; ret`)
// 0x004C3ED0: __fastcall-like (ECX = value, EDX = shift count), plain RET, writes the full EAX: result of the last call is returned in full.
// The loop count is the string length (including the first-pass `jz` on an empty string). x86 `movsx` is a (int8_t) sign extension.
// Verified in the function lab (tests/lab/FUN_005c1830.cpp; 0x004C3ED0 is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_005c1830_Rol(uint32_t value, uint32_t count) {
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x004C3ED0))(value, count);
}
} // namespace

uint32_t __fastcall FUN_005c1830(void* self, void* out1, uint32_t out2) {
    const uint8_t* s = static_cast<const uint8_t*>(h2::rdp(self, 0));
    uint32_t n = 0;
    while (s[n] != 0) ++n;
    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(out2)), 0, 0u);
    h2::wr<uint32_t>(out1, 0, 0u);
    if (n == 0) return 0u;
    uint32_t r = 0;
    do {
        const uint32_t c1 = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(*s)));
        h2::wr<uint32_t>(out1, 0, h2::rd<uint32_t>(out1, 0) ^ c1);
        h2::wr<uint32_t>(out1, 0, FUN_005c1830_Rol(h2::rd<uint32_t>(out1, 0), 8));
        const uint32_t c2 = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(*s)));
        void* const o2 = reinterpret_cast<void*>(static_cast<uintptr_t>(out2));
        const uint32_t x = h2::rd<uint32_t>(o2, 0) ^ c2;
        h2::wr<uint32_t>(o2, 0, x);
        r = FUN_005c1830_Rol(x, 9);
        ++s;
        h2::wr<uint32_t>(o2, 0, r);
    } while (--n != 0);
    return r;
}

} // namespace h2::impl
