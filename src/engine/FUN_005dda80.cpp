// FUN_005dda80 -- 0x005DDA80 -- the smaller of two SIGNED dwords, returned BY ADDRESS (std::min<int>(const int&, const int&)): ties return the first.
//
//   uint32_t __fastcall FUN_005dda80(const int32_t* a /*ECX*/, const int32_t* b /*EDX*/);      // TRUE REGISTER CONVENTION: ECX and EDX are both inputs, no stack argument, plain RET
//
//   return (*b < *a) ? b : a;                                   // signed; EAX = the address (all of EAX); `mov ecx,[edx] ; cmp ecx,[eax] ; jge` = *b >= *a keeps a
//
// Callers (direct): 0x005D7850 / 0x005D78CB (patchPrecompiledBinary), 0x005D6E1F (FUN_005d6c60), 0x005E5945: `lea edx,[..] ; lea ecx,[..] ; call ; mov eax,[eax]`.
// Verified in the function lab (tests/lab/FUN_005dda80.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005dda80(const int32_t* a, const int32_t* b) {
    const int32_t vb = *b;
    return (uint32_t)(uintptr_t)((vb < *a) ? b : a);
}

} // namespace h2::impl
