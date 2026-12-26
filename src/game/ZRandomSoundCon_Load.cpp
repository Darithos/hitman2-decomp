// ZRandomSoundCon_Load -- 0x004A3920 -- ZRandomSoundCon::Load (soundcontrol.cpp): clears flag 0x40 of this+0x8, lets 0x004A36D0 read the object's values from the value block returned by
// virtual slot 9, then reads the dword at +0x18 of each 0x68-byte record of the array at this+0x7E (this+0x76 records) from the stream with operator>> 0x0042BDE0.
//
//   uint32_t __thiscall ZRandomSoundCon_Load(ZRandomSoundCon* this, ZLoadGame* stream);        // RET 4 (vtable 0x0064DD08 slot 3)
//
//   this[0x08] &= ~0x40;
//   v = this->vf9();                          // call [vtable+0x24] (the original reads the vtable pointer before the flags store; [this+0] and [this+8] do not overlap), no stack argument, result = EAX
//   0x004A36D0(this, v);                      // __thiscall, one stack argument (RET 4), result ignored
//   count = this[0x76];  i = 0;
//   if (count > 0) do {
//       0x0042BDE0(stream, &this[0x7E][off + 0x18]);   // operator>>: __thiscall, ECX = stream, one stack argument (RET 4); array pointer re-read every iteration
//       count = this[0x76]; ++i; off += 0x68;
//   } while (i < count);
//   return (count & 0xFFFFFF00) | 1;          // `mov al,1`: EAX = the last read of this+0x76 (never the callee's result)
// pad 004A394B (`nop`) and 004A394C (`lea esp,[esp]`, 4 bytes): alignment filler executed on the fall-through into the loop, not reproduced.
// vf9's result only feeds the argument of 0x004A36D0 (a slot target that leaves EAX untouched would pass the vtable pointer there; the slot target here, 0x00422720, writes EAX).
// Callers: none direct (vtable slot only). Verified in the function lab (tests/lab/ZRandomSoundCon_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZRandomSoundCon_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08);
    h2::wr<uint32_t>(self, 0x08, flags & 0xFFFFFFBFu);
    const uint32_t v = h2::vcall<uint32_t>(self, 9);         // vtable 0x0064DD08 slot 9 (+0x24)
    h2::callThis<uint32_t>(0x004A36D0, self, v);
    int32_t count = h2::rd<int32_t>(self, 0x76);
    if (count > 0) {
        int32_t i = 0;
        uint32_t off = 0;
        do {
            const uint8_t* const arr = static_cast<const uint8_t*>(h2::rdp(self, 0x7E));
            h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arr + off + 0x18)));
            count = h2::rd<int32_t>(self, 0x76);
            ++i;
            off += 0x68;
        } while (i < count);
    }
    return (static_cast<uint32_t>(count) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
