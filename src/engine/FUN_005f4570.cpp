// FUN_005f4570 -- 0x005F4570 -- constant "true" method: ignore everything and return 1.
//
//   uint32_t __thiscall FUN_005f4570(void* this, uint32_t a1);      // RET 4 (one argument, unused); EAX = 1 (`mov eax,1`: all of EAX)
//
// No direct caller: referenced only from vtable cells (0x00661608, 0x006619F8, 0x00661F04, 0x00661F0C), so the convention is by slot: it never reads ECX or the stack argument; RET 4 pops
// one stack argument, which this declaration (the third parameter) reproduces under __fastcall (ECX and EDX are dummies).
// Verified in the function lab (tests/lab/FUN_005f4570.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005f4570(void* /*ecx*/, void* /*edx*/, uint32_t /*a1*/) {
    return 1u;
}

} // namespace h2::impl
