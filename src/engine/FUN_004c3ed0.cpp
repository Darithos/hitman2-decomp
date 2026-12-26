// FUN_004c3ed0 -- 0x004C3ED0 -- rotate left: return (a rol (b & 31)) (zttfont.cpp; callers GetNumTextures 0x004C3CFC and FUN_005C1830 at 0x005C185E / 0x005C1875).
//
//   uint32_t __fastcall FUN_004c3ed0(uint32_t a /*ECX*/, uint32_t b /*EDX*/);      // true register convention: ECX and EDX are inputs, plain RET, no stack argument
//
//   mov eax,ecx ; mov ecx,edx ; and ecx,0x1F ; rol eax,cl ; ret
//   return rotl(a, b & 31);                           // EAX is written in full; ECX is clobbered (ECX = b & 31 at the ret, not an output)
//
// Verified in the function lab (tests/lab/FUN_004c3ed0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>

namespace h2::impl {

uint32_t __fastcall FUN_004c3ed0(uint32_t a, uint32_t b) {
    return _rotl(a, static_cast<int>(b & 0x1Fu));
}

} // namespace h2::impl
