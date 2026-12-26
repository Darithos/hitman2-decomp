// FUN_0041ac70 -- 0x0041AC70 -- vtable slot 41 (0x0063C11C and 0x0063C1FC) of the heap-wrapper classes: register a freshly allocated block `p`: store the handle that
// vtable slot 50 (0x0041AC40, "new handle for p") returns in the block header [p-4], update the header check word with 0x0041ACA0, return p.
//
//   void* __thiscall FUN_0041ac70(void* this, void* p);                // RET 4; EAX = p (the argument, `mov eax,edi`)
//
//   h = this->vf050(p);                 // vtable +0xC8, __thiscall, 1 stack arg; the slot target is 0x0041AC40 in BOTH classes (RET 4)
//   [p-4] = h;
//   0x0041ACA0(p);                      // __stdcall, RET 4, takes the block pointer; ECX is set to `this` by the original but 0x0041ACA0 overwrites ECX first
//   return p;
// Convention: vtable-only (ECX = this); 0x0041ACA0 confirmed from the callers' asm (`push edi; call` with no `add esp` after it = RET 4).
// Verified in the function lab (tests/lab/FUN_0041ac70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall FUN_0041ac70(void* self, void* /*edx*/, void* p) {
    const uint32_t h = h2::vcall<uint32_t>(self, 50, p);
    wr<uint32_t>(static_cast<uint8_t*>(p) - 4, 0, h);
    h2::callStd<void>(0x0041ACA0, p);
    return p;
}

} // namespace h2::impl
