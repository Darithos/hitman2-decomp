// ZItemTemplate vtable slot 5 -- 0x00472C10 -- write the template's two fields through the archive object `ar` (ESI/EDI in the original).
//
//   uint32_t __thiscall ZItemTemplate_vf005(ZItemTemplate* this, void* ar);   // RET 4; EAX = (result of the last call 0x0042BDC0 & 0xFFFFFF00) | 1
//
//   0x0043F0B0(this, ar)                      base part (__thiscall on this, 1 stack arg)
//   0x0042BFF0(ar, [this+0x70])               (__thiscall on ar, 1 stack arg; the field is re-read AFTER the previous call)
//   0x0042BDC0(ar, [this+0x5C])               (__thiscall on ar, 1 stack arg; the field is re-read AFTER the previous call)
//   `mov al,1; ret 4`: ONLY AL is written, so bits 8..31 of EAX are what the last call 0x0042BDC0 left there (it returns its this = ar in the real game).
// That is not the caller's entry EAX, so no `entryEax` parameter is needed; the callee's EAX is.
// Verified in the function lab (tests/lab/ZItemTemplate_vf005.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf005(void* self, void* /*edx*/, void* ar) {
    h2::callThis<uint32_t>(0x0043F0B0, self, ar);
    h2::callThis<uint32_t>(0x0042BFF0, ar, h2::rd<uint32_t>(self, 0x70));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, ar, h2::rd<uint32_t>(self, 0x5C));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
