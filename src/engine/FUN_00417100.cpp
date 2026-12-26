// FUN_00417100 -- 0x00417100 (36 bytes) -- sysinterfaceps2 (guess from the tracked row before it): vtable slot 85 of the system-interface vtable 0x0063BEC0
// (the dword 0x0063C014): read bit 5 of the flag byte of entry i of the 5-byte records at this+0xD08, and when bit 2 of that byte is set, clear bit 5.
// (The same code as FUN_00417040 on the second table, +0xD08 instead of +0x808.)
//
//   uint32_t __thiscall FUN_00417100(void* this, uint32_t i);     // RET 4; ECX read first (`lea ecx,[ecx+eax*4]`): a method
//
//   p = this + 5*i + 0xD08 (32-bit wrap) ;  b = *p ;  al = (b >> 5) & 1 ;  if (b & 4) *p = b & 0xDF ;  return EAX ;
// EAX AT THE RET: EAX = i (`mov eax,[esp+4]`), then only AL is written (`mov al,cl ; shr al,5 ; and al,1`): EAX = (i & 0xFFFFFF00) | ((b >> 5) & 1). No entryEax.
// Referenced only by the vtable slot (no direct caller). No globals.
// Verified in the function lab (tests/lab/FUN_00417100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417100(void* self, void* /*edx*/, uint32_t i) {
    void* const p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + i * 5u + 0xD08u);
    const uint8_t b = h2::rd<uint8_t>(p, 0);
    if (b & 4u) h2::wr<uint8_t>(p, 0, static_cast<uint8_t>(b & 0xDFu));
    return (i & 0xFFFFFF00u) | static_cast<uint32_t>((b >> 5) & 1u);
}

} // namespace h2::impl
