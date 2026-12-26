// CCheckVisible_Load -- 0x0048DE30 -- deserialises a check-visible event (checkvisible.cpp) from the stream object passed as argument (mirror of CCheckVisible_Save).
//
//   uint32_t __thiscall CCheckVisible_Load(void* this, void* stream);   // RET 4
//
// [this+0x08] &= ~0x40;
// stream->vf[0x18/4 = 6](this+0x7E,  0x640);       // two virtual calls on the stream (raw read: pointer, byte count), 2 stack args each, results ignored
// stream->vf[0x18/4 = 6](this+0x6BE, 0x15180);     // the vtable is re-read between the two calls
// 0x0042BDE0(stream, this+0x1583E);  0x0042BDE0(stream, this+0x15842);   // __thiscall, 1 stack arg (an address), RET 4, returns ECX (stream) in full
// EAX = (result of the last call & 0xFFFFFF00) | 1    (`mov al,1`)
// The slot number is only the call displacement (the stream's class is not known here).
// Verified in tests/lab/CCheckVisible_Load.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CCheckVisible_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu;
    h2::wr<uint32_t>(self, 0x08, flags);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::vcall<uint32_t>(stream, 6, base + 0x7Eu, 0x640u);
    h2::vcall<uint32_t>(stream, 6, base + 0x6BEu, 0x15180u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x1583Eu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x15842u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
