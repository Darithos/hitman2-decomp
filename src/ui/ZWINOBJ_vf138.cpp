// ZWINOBJ::vf138 -- 0x004BA0C0 -- vf136(vf147(), -1).
//
//   uint32_t __thiscall ZWINOBJ_vf138(ZWINOBJ* this);                                                 // RET; EAX = the result of the vf136 call (callers use it)
//
// vt = this's vtable (read once);  r = vt[147](this);  return vt[136](this, r, -1);
// `push -1` precedes the vf147 call but belongs to vf136 (vf147 takes no stack argument, vf136 pops 8): `push -1; call [edi+0x24C]; push eax; mov ecx,esi; call [edi+0x220]`.
// 2026-11-18: nested-call arity corrected (tools/audit_nested_args.py): the push before the inner call is an argument of the OUTER call.
// Verified in the function lab (tests/lab/ZWINOBJ_vf138.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf138(void* self, void* /*edx*/) {
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t r = reinterpret_cast<uint32_t(__thiscall*)(void*)>(vt[147])(self);
    return reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t)>(vt[136])(self, r, 0xFFFFFFFFu);
}

} // namespace h2::impl
