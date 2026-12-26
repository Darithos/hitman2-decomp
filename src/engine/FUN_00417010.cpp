// FUN_00417010 -- 0x00417010 (34 bytes) -- sysinterfaceps2 (guess from the tracked row before it): vtable slot 30 of the system-interface vtable 0x0063BEC0
// (the dword 0x0063BF38): read bit 7 of the flag byte of entry i of the 5-byte records at this+0x808, and when bit 1 of that byte is set, clear bit 7.
//
//   uint32_t __thiscall FUN_00417010(void* this, uint32_t i);     // RET 4; ECX read first (`lea ecx,[ecx+eax*4]`): a method
//
//   p = this + 5*i + 0x808 (32-bit wrap: `lea ecx,[ecx+eax*4] ; lea edx,[eax+ecx+0x808]`) ;  b = *p ;
//   al = b >> 7 ;  if (b & 2) *p = b & 0x7F ;  return EAX ;
// EAX AT THE RET: EAX = i (`mov eax,[esp+4]`), then only AL is written (`mov al,cl ; shr al,7`): EAX = (i & 0xFFFFFF00) | (b >> 7). Fully defined by
// the argument: no entryEax.
// Referenced only by the vtable slot (no direct caller). No globals.
// Verified in the function lab (tests/lab/FUN_00417010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00417010(void* self, void* /*edx*/, uint32_t i) {
    void* const p = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + i * 5u + 0x808u);
    const uint8_t b = h2::rd<uint8_t>(p, 0);
    if (b & 2u) h2::wr<uint8_t>(p, 0, static_cast<uint8_t>(b & 0x7Fu));
    return (i & 0xFFFFFF00u) | static_cast<uint32_t>(b >> 7);
}

} // namespace h2::impl
