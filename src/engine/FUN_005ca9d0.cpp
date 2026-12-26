// FUN_005ca9d0 -- 0x005CA9D0 -- zanimfile: SAVE of a record (dword, dword, byte, unaligned dword, unaligned dword) to a stream through global function pointers.
//
//   uint32_t __thiscall FUN_005ca9d0(void* this, void* stream);   // RET 4; ECX read (ESI = this)
//
//   w1 = *(fn*)0x00664408 (read at its call), wd = *(fn*)0x006643F4 (EBX, read after the first call), wb = *(fn*)0x00664404 (read at its call); __thiscall(stream, value) RET 4.
//   w1(stream, [this]) ; wd(stream, [this+4]) ; wb(stream, (uint8_t)[this+8]) ; wd(stream, [this+0xD]) ; return wd(stream, [this+0x11]) ;
// EAX AT THE RET: the result of the last call (pointer dwords are .rdata constants, no callee-EAX preload; limit noted in the lab test).
// Verified in the function lab (tests/lab/FUN_005ca9d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca9d0(void* self, void* /*edx*/, void* stream) {
    const uint32_t f0 = h2::rd<uint32_t>(self, 0x0);
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664408), stream, f0);
    const uintptr_t wd = h2::g<uint32_t>(0x006643F4);
    h2::callThis<uint32_t>(wd, stream, h2::rd<uint32_t>(self, 0x4));
    const uint32_t b = h2::rd<uint8_t>(self, 0x8);
    h2::callThis<uint32_t>(h2::g<uint32_t>(0x00664404), stream, b);
    h2::callThis<uint32_t>(wd, stream, h2::rd<uint32_t>(self, 0xD));
    return h2::callThis<uint32_t>(wd, stream, h2::rd<uint32_t>(self, 0x11));
}

} // namespace h2::impl
