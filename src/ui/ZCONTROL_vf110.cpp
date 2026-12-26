// ZCONTROL vtable slot 110 -- 0x004BEFD0 -- load the control's state from a game-state stream (stream = the object in `edi`, the single stack argument).
//
//   uint32_t __thiscall ZCONTROL_vf110(ZCONTROL* this, ZStream* stream);        // RET 4; EAX = the value of the original's local slot (see below)
//
// 0x0042F6C0(this, stream)               base-class vf110 (__thiscall: ECX = this still holds the entry value; RET 4)             -- result ignored
// 0x005C0460(stream, &arg, 1)            __thiscall on the STREAM, RET 8: reads 1 dword into *ptr. Called with the address of the original's own
//                                        STACK ARGUMENT slot (it is overwritten!), then
// 0x005C0460(stream, &local, 1)          with the address of the original's one local dword (`push ecx` at entry: it starts out holding `this`!), then
// 0x005C0460(stream, this+0x68, 1)
// if ((uint8_t)0x005BF8E0(stream) == 8)  (__thiscall, no stack args; only AL is tested)
//     0x005C0240(stream, this+0x78, 1); (this+0x7C); (this+0x80); (this+0x84)         (0x005C0240 is a 5-byte `jmp 0x005C0460`; same convention)
// 0x005BF900(stream)                     (__thiscall, no stack args; result ignored)
// if (arg != 0) this->0x6C |= 1;         arg = the stack argument slot RE-READ from memory (0x005C0460 may have overwritten it; the pointer itself was
//                                        kept in EDI for the calls)
// this->0x70 = 1;
// if (local != 0) this->0x6C |= 2;       local = re-read from memory
// return local;                          EAX at the RET is `mov eax,[esp+8]` = the local dword (the value the second 0x005C0460 call stored there, or
//                                        `this` if that call did not store anything).
// The callee 0x005C0460 writes exactly 1 dword per call here (count 1), so the 4-byte local has the room the original has.
// Verified in the function lab (tests/lab/ZCONTROL_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCONTROL_vf110(void* self, void* /*edx*/, uint32_t stream) {
    void* const strm = reinterpret_cast<void*>(static_cast<uintptr_t>(stream));        // kept in EDI by the original; `stream` itself is overwritten below
    uint32_t local = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));         // `push ecx` at entry: the slot starts out holding `this`
    h2::callThis<uint32_t>(0x0042F6C0, self, stream);
    h2::callThis<uint32_t>(0x005C0460, strm, &stream, 1u);
    h2::callThis<uint32_t>(0x005C0460, strm, &local, 1u);
    h2::callThis<uint32_t>(0x005C0460, strm, reinterpret_cast<uint8_t*>(self) + 0x68, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, strm) & 0xFFu) == 8u) {
        h2::callThis<uint32_t>(0x005C0240, strm, reinterpret_cast<uint8_t*>(self) + 0x78, 1u);
        h2::callThis<uint32_t>(0x005C0240, strm, reinterpret_cast<uint8_t*>(self) + 0x7C, 1u);
        h2::callThis<uint32_t>(0x005C0240, strm, reinterpret_cast<uint8_t*>(self) + 0x80, 1u);
        h2::callThis<uint32_t>(0x005C0240, strm, reinterpret_cast<uint8_t*>(self) + 0x84, 1u);
    }
    h2::callThis<uint32_t>(0x005BF900, strm);
    if (stream != 0u) wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) | 1u);
    const uint32_t result = local;
    wr<uint32_t>(self, 0x70, 1u);
    if (result != 0u) wr<uint32_t>(self, 0x6C, rd<uint32_t>(self, 0x6C) | 2u);
    return result;
}

} // namespace h2::impl
