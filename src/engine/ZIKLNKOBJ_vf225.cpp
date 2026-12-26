// ZIKLNKOBJ vtable slot 225 -- 0x00471010 -- if the sub-object at this+0x1A0 does not report "negative" (0x0046FE30), set it to the float 0.8 through 0x0046FBC0(0.8f, 1).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf225(ZIKLNKOBJ* this);                       // plain RET; EAX = the result of the last callee that ran (full EAX, see below)
//
// sub = this + 0x1A0
// r = callThis(0x0046FE30, sub);                  // __thiscall, no stack args: `mov eax,[ecx+0x35] ; test eax,eax ; setl al ; ret`
// if (AL(r) != 0) return r;                       // the original tests AL only (`test al,al`) and returns the callee's whole EAX
// return callThis(0x0046FBC0, sub, 0x3F4CCCCD /* 0.8f */, 1);       // __thiscall, RET 8; EAX = its result
//
// EAX AT THE RET: the result of one of the two callees, both of which write ALL of EAX on every path regardless of the EAX they are entered with (read in the asm):
//   0x0046FE30  mov eax,[ecx+0x35] first (the loaded dword), then only AL replaced by setl: bits 8..31 are bits 8..31 of that dword, not the caller's EAX;
//   0x0046FBC0  mov eax,[esp+0xc] at 0x0046FBD1 before any branch, every later write is partial/full on top of that (fnstsw ax, mov al, lea eax, call result).
// So no entry-EAX preload thunk is needed. Verified in the function lab (tests/lab/ZIKLNKOBJ_vf225.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf225(void* self, void* /*edx*/) {
    void* const sub = static_cast<uint8_t*>(self) + 0x1A0;
    const uint32_t r = h2::callThis<uint32_t>(0x0046FE30, sub);
    if ((r & 0xFFu) != 0u) return r;
    return h2::callThis<uint32_t>(0x0046FBC0, sub, 0x3F4CCCCDu, 1u);
}

} // namespace h2::impl
