// FUN_0048bdd0 -- 0x0048BDD0 -- Init(ZGEOM*, DBREAD&) of the actor-collision class (actorcollision.cpp): reads the collision parameters from the script reader, then asks the owner object for a position.
//
//   uint32_t __thiscall FUN_0048bdd0(void* this, uint32_t unusedGeom, void* reader);     // RET 8: the FIRST stack argument is never read, the second is the reader; EAX = the dword at this+0x7E
//
//   this->vf21(0x3F000000 /*0.5f*/);                          // slot 21 (0x54) of this's own vtable, pops 1 (RET 4), result ignored (EAX is overwritten by the next call)
//   float [this+0x72] = 0x005C1240(reader);                   // operator float: __thiscall, no stack arg, value in ST0, stored with FSTP dword
//   [this+0xB2]       = 0x005C1430(reader);                   // operator int/uint: __thiscall, no stack arg, full EAX
//   word [this+0xB6]  = (uint16)0x005C1530(reader);           // operator ushort: __thiscall, no stack arg, only AX stored
//   word [this+0xB8]  = (uint16)0x005C1530(reader);
//   owner = [this+0x6E];  owner->vf33(this+0x8E, this+0x76);  // slot 33 (0x84) of the OWNER's vtable, 2 pushed args, pops 2 (RET 8), result ignored
//   [this+0x82] = [this+0x76];  [this+0x86] = [this+0x7A];  [this+0x8A] = [this+0x7E];     // three dword copies (the slot may have written +0x76..+0x81)
//   return [this+0x7E];                                       // EAX = the last dword loaded (`mov eax,[edi+8]`), full
//
// x87: the only x87 instruction is the FSTP of the 005C1240 result: `callThis<float>` + a float store is exactly that (the callee is mocked in the lab, not run). No compare, no status word.
// Mixed-pop check (rule (m)): slot 21 on `this`: every ZGEOM-family vtable pops 1 (RET 4) (115 tables read with tools/audit_nested_args: all (1,)); slot 33 on the owner [this+0x6E] (an actor, ZGEOM family): all 114
// tables pop 2 (the only table that differs, ZWINOBJSPRITEHOLDER with pop 0 at slot 33, is a UI object). The pushes of each call are consumed by that call: not a naked case.
// Callee-EAX: no virtual result reaches EAX (the function ends with a memory load). No global. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/FUN_0048bdd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048bdd0(void* self, void* /*edx*/, uint32_t /*unusedGeom*/, void* reader) {
    h2::vcall<uint32_t>(self, 21, 0x3F000000u);
    const float f = h2::callThis<float>(0x005C1240, reader);
    h2::wr<float>(self, 0x72, f);
    const uint32_t i = h2::callThis<uint32_t>(0x005C1430, reader);
    h2::wr<uint32_t>(self, 0xB2, i);
    const uint32_t a = h2::callThis<uint32_t>(0x005C1530, reader);
    h2::wr<uint16_t>(self, 0xB6, static_cast<uint16_t>(a));
    const uint32_t b = h2::callThis<uint32_t>(0x005C1530, reader);
    h2::wr<uint16_t>(self, 0xB8, static_cast<uint16_t>(b));
    void* const owner = h2::rdp(self, 0x6E);
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(owner, 33, static_cast<void*>(base + 0x8E), static_cast<void*>(base + 0x76));
    h2::wr<uint32_t>(self, 0x82, h2::rd<uint32_t>(base + 0x76, 0));
    h2::wr<uint32_t>(self, 0x86, h2::rd<uint32_t>(base + 0x76, 4));
    const uint32_t last = h2::rd<uint32_t>(base + 0x76, 8);
    h2::wr<uint32_t>(self, 0x8A, last);
    return last;
}

} // namespace h2::impl
