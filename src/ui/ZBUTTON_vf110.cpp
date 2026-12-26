// ZBUTTON vtable slot 110 -- 0x004BEA70 -- load the button from a stream: base ZCONTROL load, then a state dword and three more dwords (+0xA4, +0xAC, +0xB0), then a skip.
//
//   uint32_t __thiscall ZBUTTON_vf110(ZBUTTON* this, ZStream* stream);        // RET 4; EAX = (mode == 0) ? 0 : mode - 1, see below
//
// callThis(0x004BEFD0, this, stream);                                          // ZCONTROL_vf110 (base load), RET 4; result ignored
// uint32_t mode = (uint32_t)stream;                                            // the original reuses its OWN STACK ARGUMENT SLOT as the output variable: `lea eax,[esp+0x10]`
// callThis(0x005C0460, stream, &mode, 1);                                      // stream->ReadDwords(ptr, count=1): writes one dword (4 bytes) through ptr; RET 8
//                                                                              //   if the stream callee writes nothing (an unknown record type), `mode` keeps the stream pointer value
// callThis(0x005C0240, stream, this + 0xA4, 1);  callThis(0x005C0240, stream, this + 0xAC, 1);  callThis(0x005C0240, stream, this + 0xB0, 1);    // the same reader through its jmp thunk
// callThis(0x005BF900, stream);                                                // stream->SkipRecord(); result overwritten later
// this->0x70 = (mode == 1) ? 0x10 : 1;                                         // `mode` is RE-READ from the slot after the calls
// return (mode == 0) ? 0 : mode - 1;
//
// EAX AT THE RET: the flags math of `sub eax,0 / jz / dec eax / jnz` leaves EAX = mode - 1 when mode != 0 (so 0 for mode == 1) and 0 when mode == 0 (the `sub eax,0` result,
// NOT 0xFFFFFFFF). Callers may read it. `mode` is exactly the 4-byte slot the original passes (the reader writes one dword for count == 1; the loop ends after it).
// Verified in the function lab (tests/lab/ZBUTTON_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBUTTON_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x004BEFD0, self, stream);
    uint32_t mode = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x005C0460, stream, &mode, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xA4, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xAC, 1u);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<uint8_t*>(self) + 0xB0, 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    const uint32_t m = mode;
    wr<uint32_t>(self, 0x70, m == 1u ? 0x10u : 1u);
    return m == 0u ? 0u : m - 1u;
}

} // namespace h2::impl
