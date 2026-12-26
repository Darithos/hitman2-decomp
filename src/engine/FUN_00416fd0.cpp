// FUN_00416fd0 -- 0x00416FD0 -- sysinterfaceps2.cpp (census r1225, no Ghidra function): virtual method (refs: vtable table 0x0063BEC0, slot dword 0x0063BFFC).
// Clears bit 4 of the flag byte of record i (5-byte records at this+0x808) when bit 3 of that byte is set; returns AL = 0.
//
//   uint32_t __thiscall FUN_00416fd0(void* this, uint32_t i);   // RET 4; reads ECX (this) and [esp+4] (i): thiscall, one stack argument
//
//   p = this + i*5 + 0x808 ;  b = *p ;  if (b & 8) *p = b & 0xEF ;  AL = 0
//
// EAX at the RET: the original loads i into EAX, overwrites only AL (`mov al,[ecx]` then `xor al,al`), so EAX = i & 0xFFFFFF00 (full EAX compared).
// The address arithmetic wraps modulo 2^32 like the original's LEAs. Size 29 (0x00416FD0..0x00416FEC; checked with capstone over the exe bytes, NOP filler follows the RET 4).
// Verified in the function lab (tests/lab/FUN_00416fd0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00416fd0(void* self, void* /*edx*/, uint32_t i) {
    uint8_t* const p = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(self) + i * 5u + 0x808u);
    const uint8_t b = *p;
    if (b & 8u) *p = static_cast<uint8_t>(b & 0xEFu);
    return i & 0xFFFFFF00u;
}

} // namespace h2::impl
