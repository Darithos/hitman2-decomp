// FUN_005b2b40 -- 0x005B2B40 -- length of the C string held by a small string object: strlen(this->[0]). Called with ECX = the object (FUN_004034f0, AllocSequence, ControlSceneChange,
// ParseOptions ...: `lea ecx,[..] ; call ; test eax,eax`).
//
//   uint32_t __thiscall FUN_005b2b40(void* this);     // plain RET, no stack argument; EAX = the length, all of EAX (`mov eax,ecx` after `repne scasb ; not ecx ; dec ecx`)
//
//   s = this->[0] ; n = 0 ; while (s[n] != 0) ++n ; return n;
//
// EDI is saved and restored by the original (so does the compiler here). Verified in the function lab (tests/lab/FUN_005b2b40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b2b40(void* self, void* /*edx*/) {
    const void* const s = h2::rdp(self, 0);
    uint32_t n = 0;
    while (h2::rd<uint8_t>(s, n) != 0u) ++n;
    return n;
}

} // namespace h2::impl
