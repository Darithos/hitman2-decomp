// FUN_005dda70 -- 0x005DDA70 -- the smaller of two unsigned dwords, returned BY ADDRESS (std::min<unsigned>(const unsigned&, const unsigned&)): ties return the first.
//
//   uint32_t __fastcall FUN_005dda70(const uint32_t* a /*ECX*/, const uint32_t* b /*EDX*/);    // TRUE REGISTER CONVENTION: ECX and EDX are both inputs, no stack argument, plain RET
//
//   return (*b < *a) ? b : a;                                   // EAX = the address (all of EAX); `mov ecx,[edx] ; cmp ecx,[eax] ; jnc` = *b >= *a keeps a
//
// Callers (direct): 0x005D727D in loadDependencies: `lea edx,[esp+0x3c] ; lea ecx,[esp+0x28] ; call ; mov eax,[eax]` (reads the result through the returned pointer).
// Verified in the function lab (tests/lab/FUN_005dda70.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005dda70(const uint32_t* a, const uint32_t* b) {
    const uint32_t vb = *b;
    return (uint32_t)(uintptr_t)((vb < *a) ? b : a);
}

} // namespace h2::impl
