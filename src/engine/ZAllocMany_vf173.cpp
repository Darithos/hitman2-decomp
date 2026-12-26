// ZAllocMany vtable slot 173 -- 0x004606E0 -- load: clear bit 6 of this->0x08, apply the reader object this.vf9() returns (0x00460590), read the dword this->0x7C from the stream
// (0x0042BDE0). Returns a bool in AL (always true).
//
//   uint32_t __thiscall ZAllocMany_vf173(ZAllocMany* this, void* stream);          // RET 4; EAX = (0x0042BDE0 result & 0xFFFFFF00) | 1
//
// this->0x08 &= 0xFFFFFFBF;
// v = this.vf9();                            (slot 9 = [vt+0x24], no stack args; its full EAX is pushed as the argument of the next call)
// 0x00460590(this, v)                        (__thiscall, RET 4; result ignored)
// r = 0x0042BDE0(stream, this + 0x7C)        (__thiscall on the stream, RET 4: stream.vf6(this+0x7C, 4); the ADDRESS this+0x7C is the argument)
// return (r & 0xFFFFFF00) | 1;               (`mov al,1` right after the call: only AL is written)
//
// EAX AT THE RET: only AL is defined by this function; bits 8..31 are the 0x0042BDE0 result. That callee writes EAX in full on its only path (mov eax,esi = the stream
// pointer), so the caller's EAX before the call cannot leak: a plain callThis is exact. Declared uint32_t so those bits are reproduced.
// Verified in the function lab (tests/lab/ZAllocMany_vf173.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf173(void* self, void* /*edx*/, void* stream) {
    wr<uint32_t>(self, 0x08, rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);
    h2::callThis<void>(0x00460590, self, v);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x7Cu);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
