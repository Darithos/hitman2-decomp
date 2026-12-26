// ZSNDOBJ vtable slot 6 -- 0x00454C80 -- load (deserialise) hook: let the ZGEOM base loader read its part of the stream, then read this's two fields (an int at +0x1C, a bool at +0x20)
// from the stream and resolve the stored sound reference through the engine into this+0x18.
//
//   uint32_t __thiscall ZSNDOBJ_vf006(ZSNDOBJ* this, void* stream);      // RET 4; EAX: see below
//
// r1 = 0x0043BC30(this, stream);                  // ZGEOM base loader, __thiscall, RET 4; the caller uses only AL (`test al,al`)
// if (AL(r1) == 0) return r1;                      // EAX = the callee's full result (AL = 0): `pop esi; pop ebx; ret 4` after the test
// 0x0042BDE0(stream /*ECX*/, this + 0x1C);         // stream >> int*   __thiscall, RET 4, result ignored
// 0x0042BE20(stream /*ECX*/, this + 0x20);         // stream >> bool*  __thiscall, RET 4, result ignored
// v = this->+0x1C;                                 // read AFTER the two stream calls (they write the field)
// r = 0x004242C0([[0x006A8C64] + 0x98] /*ECX, unused by the callee*/, v);     // SRefToPtr: __thiscall, RET 4 (reads g_pSysInterface itself, tail-calls a virtual of the +0x189C helper)
// this->+0x18 = r;
// return (r & 0xFFFFFF00) | 1;                     // `mov al,1` after the stores: only AL is written, bits 8..31 stay r's
// Callee-EAX: 0x0043BC30 (non-leaky: its EAX comes from `mov eax,[esp+0xC]` inside, then `mov al,1`), 0x004242C0 (non-leaky per tools/audit_callee_eax.py: `xor eax,eax` or a tail
// jmp [edx+0x100] into slot 64 of the helper class, no target of which leaves EAX untouched): both results are returned bit for bit, so a plain call returns the original's EAX.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZSNDOBJ_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSNDOBJ_vf006(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r1 & 0xFFu) == 0) return r1;
    h2::callThis<void*>(0x0042BDE0, stream, static_cast<void*>(s + 0x1C));
    h2::callThis<void*>(0x0042BE20, stream, static_cast<void*>(s + 0x20));
    const uint32_t v = h2::rd<uint32_t>(self, 0x1C);
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004242C0, engine, v);
    h2::wr<uint32_t>(self, 0x18, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
