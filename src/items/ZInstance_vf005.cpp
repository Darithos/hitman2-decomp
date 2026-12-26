// ZInstance vtable slot 5 -- 0x004423A0 -- save: run the ZGROUP base save, then write the dword at this+0x5C into the save stream.
//
//   uint32_t __thiscall ZInstance_vf005(ZInstance* this, ZSaveGame* stream);          // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream's operator<< (it returns the stream)
//
// 0x0043F0B0(this, stream)               (__thiscall, one stack arg, RET 4; result ignored)
// r = 0x0042BDC0(stream, this[+0x5C])    (ZSaveGame::operator<<(int), __thiscall on the stream, one stack arg, RET 4; the field is read AFTER the base call)
// mov al, 1 ; ret 4                      -> only AL is written: EAX bits 8..31 are what 0x0042BDC0 left there. Returned as a full uint32_t, not a bool.
//
// Verified in the function lab (tests/lab/ZInstance_vf005.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZInstance_vf005(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x0043F0B0, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x5C));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
