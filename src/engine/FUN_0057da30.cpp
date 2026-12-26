// FUN_0057da30 -- 0x0057DA30 -- vtable getter (slot 14 of the vtable 0x0065D918): return the constant 0x00695F7C (the address of a constant in the exe image, the string "Item_If").
//
//   const char* __thiscall FUN_0057da30(void* this);       // plain RET, no stack argument, ECX is not read; EAX = 0x00695F7C (`mov eax,imm32`: all of EAX)
//
// Referenced only by the vtable data at 0x0065D950 (no direct caller). Verified in the function lab (tests/lab/FUN_0057da30.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0057da30(void* /*ecx*/, void* /*edx*/) {
    return 0x00695F7Cu;
}

} // namespace h2::impl
