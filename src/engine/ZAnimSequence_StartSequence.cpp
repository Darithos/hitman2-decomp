// ZAnimSequence_StartSequence -- 0x004B25D0 -- start the sequence: run the setup routine, notify through virtual slot 22 with 0x10, copy the current game time into this->0x8D and mark the
// sequence as running. Called from Command (0x004B263B, `call 0x004B25D0` with ECX = this and nothing pushed) and through a vtable.
//
//   uint32_t __thiscall ZAnimSequence_StartSequence(void* this);   // plain RET, no stack argument; EAX = sys + 0x38 (`lea eax,[ecx+0x38]`, all of EAX)
//
//   0x004B25A0(this);                          // __thiscall, no stack argument, plain RET (reads ECX first); result dead
//   this->vf22(0x10);                          // [eax+0x58]: push 0x10 ; ECX = this ; the callee pops it (RET 4); result dead (EAX is overwritten by the `lea` below)
//   p = [0x006A8C64] + 0x38;                   // g_pSysInterface (pointer global, read once, unchecked): &game time
//   if (this + 0x8D != p) dword[this + 0x8D] = dword[p];     // `cmp ecx,eax ; jz` : no copy in the (impossible in the game, driven in the lab) alias case
//   byte[this + 0x91] = 1;
//   return p;
//
// The vtable pointer is read after the first call (`mov eax,[esi]`), the global after the virtual call. Unaligned dword at +0x8D, like the original.
// Verified in the function lab (tests/lab/ZAnimSequence_StartSequence.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAnimSequence_StartSequence(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004B25A0, self);
    h2::vcall<uint32_t>(self, 22, 0x10u);
    const uint8_t* const sys = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
    const uint8_t* const src = sys + 0x38;
    uint8_t* const dst = static_cast<uint8_t*>(self) + 0x8D;
    if (dst != src) h2::wr<uint32_t>(self, 0x8D, h2::rd<uint32_t>(src, 0));
    h2::wr<uint8_t>(self, 0x91, 1);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src));
}

} // namespace h2::impl
