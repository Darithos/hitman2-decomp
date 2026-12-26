// FUN_0057cb70 -- 0x0057CB70 -- vtable getter (slot 14 of the vtable 0x0065D8D0): return the constant 0x00695F90 (the address of a constant in the exe image, the string "Engine_If").
//
//   const char* __thiscall FUN_0057cb70(void* this);       // plain RET, no stack argument, ECX is not read; EAX = 0x00695F90 (`mov eax,imm32`: all of EAX)
//
// Referenced only by the vtable data at 0x0065D908 (no direct caller). Verified in the function lab (tests/lab/FUN_0057cb70.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0057cb70(void* /*ecx*/, void* /*edx*/) {
    return 0x00695F90u;
}

} // namespace h2::impl
