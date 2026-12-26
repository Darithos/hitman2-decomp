// FUN_005ed3a0 -- 0x005ED3A0 -- (sound.cpp; vtable method, no direct caller) clear three fields of the object (byte +0x04, unaligned dwords +0x11 and +0x15), then reset the
// sub-object at this+0x2045 through 0x00628BC0.
//
//   uint32_t __thiscall FUN_005ed3a0(void* this);       // plain RET, no stack argument; EAX = the target's EAX (0x00628BC0 starts `xor eax,eax` and ends in a plain `ret`: always 0)
//
//   xor eax,eax ; mov [ecx+4],al ; mov [ecx+0x11],eax ; mov [ecx+0x15],eax ; add ecx,0x2045 ; jmp 0x00628BC0
//
// tail jmp 0x00628BC0 as call: target takes no stack args (RET) (rule (k)); it reads only ECX (writes EAX with `xor eax,eax` before anything else, never reads EDX), so a C++ call
// with ECX = this+0x2045 is the same call; its EAX is returned in full.
// Verified in the function lab (tests/lab/FUN_005ed3a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ed3a0(void* self, void* /*edx*/) {
    h2::wr<uint8_t>(self, 0x04, 0);
    h2::wr<uint32_t>(self, 0x11, 0);
    h2::wr<uint32_t>(self, 0x15, 0);
    return h2::callThis<uint32_t>(0x00628BC0, static_cast<uint8_t*>(self) + 0x2045);
}

} // namespace h2::impl
