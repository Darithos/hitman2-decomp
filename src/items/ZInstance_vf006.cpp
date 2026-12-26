// ZInstance vtable slot 6 -- 0x004423C0 -- load: run the ZGROUP base load, then read a dword from the load stream into this+0x5C.
//
//   uint32_t __thiscall ZInstance_vf006(ZInstance* this, ZLoadGame* stream);          // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the stream's operator>> (it returns the stream)
//
// 0x0043F130(this, stream)               (__thiscall, one stack arg, RET 4; result ignored)
// r = 0x0042BDE0(stream, this + 0x5C)    (ZLoadGame::operator>>(int*), __thiscall on the stream, one stack arg = the ADDRESS of the field, RET 4; it writes 4 bytes there)
// mov al, 1 ; ret 4                      -> only AL is written: EAX bits 8..31 are what 0x0042BDE0 left there. Returned as a full uint32_t, not a bool.
//
// Verified in the function lab (tests/lab/ZInstance_vf006.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZInstance_vf006(void* self, void* /*edx*/, void* stream) {
    h2::callThis<void>(0x0043F130, self, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x5C);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
