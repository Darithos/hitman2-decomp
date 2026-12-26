// ZSelectNotify_Load -- 0x004A1D40 -- load the ZSelectNotify: clear flag bit 6 of this->0x08 and read five fields back from the save stream with the operator>> helpers
// 0x0042BDE0 (dword, destination pointer) and 0x0042BDA0 (word, destination pointer).
//
//   uint32_t __thiscall ZSelectNotify_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (0x0042BDE0)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BDE0(stream, this+0x72); 0x0042BDA0(stream, this+0x76); 0x0042BDE0(stream, this+0x78); 0x0042BDA0(stream, this+0x7C); r = 0x0042BDE0(stream, this+0x7E);
//   (each __thiscall, ECX = stream, one stack argument = the ADDRESS of the field, RET 4)
//   return (r & 0xFFFFFF00) | 1;     // `mov al,1`: only AL is written after the last call
//
// Callee-EAX: 0x0042BDE0 ends `mov eax,esi` after its virtual call: it writes all of EAX on its single path, a plain call is enough.
// No direct caller found in the dump (vtable slot). Verified in the function lab (tests/lab/ZSelectNotify_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSelectNotify_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x76);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x78);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x7C);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x7E);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
