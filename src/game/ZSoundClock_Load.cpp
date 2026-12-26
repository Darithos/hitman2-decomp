// ZSoundClock_Load -- 0x004A61B0 -- ZSoundClock::Load (soundcontrol.cpp): clears flag 0x40 of this+0x8, lets 0x004A60F0 read the object's values from the value block returned by virtual
// slot 9, then reads three fields from the load stream with a CHAINED operator>> (each call returns the stream, the next call uses that result as its receiver).
//
//   uint32_t __thiscall ZSoundClock_Load(ZSoundClock* this, ZLoadGame* stream);        // RET 4 (vtable 0x0064D568 slot 3)
//
//   this[0x08] &= ~0x40;
//   v = this->vf9();                          // call [vtable+0x24], no stack argument (vtable pointer read before the flags store; [this+0] and [this+8] do not overlap)
//   0x004A60F0(this, v);                      // __thiscall, one stack argument (RET 4), result ignored
//   r1 = 0x0042BDE0(stream, &this[0x1D2]);    // operator>>: __thiscall, ECX = receiver, one stack argument (RET 4); returns the receiver (`mov eax,esi`) on every path
//   r2 = 0x0042BDE0(r1,     &this[0x1F2]);    // `mov ecx,eax ; call`: the receiver is the PREVIOUS RESULT
//   r3 = 0x0042BDE0(r2,     &this[0x1EE]);
//   return (r3 & 0xFFFFFF00) | 1;             // `mov al,1`: upper bits = the last call's result
// The argument pushes are in the order 0x1EE, 0x1F2, 0x1D2 (the calls consume them top first). vf9's result only feeds the argument of 0x004A60F0 (the slot target 0x00422720 writes EAX).
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZSoundClock_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundClock_Load(void* self, void* /*edx*/, void* stream) {
    const uint8_t* const me = static_cast<const uint8_t*>(self);
    auto P = [me](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(me + off)); };
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08);
    h2::wr<uint32_t>(self, 0x08, flags & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);         // vtable 0x0064D568 slot 9 (+0x24)
    h2::callThis<uint32_t>(0x004A60F0, self, v);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDE0, stream, P(0x1D2));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r1)), P(0x1F2));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r2)), P(0x1EE));
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
