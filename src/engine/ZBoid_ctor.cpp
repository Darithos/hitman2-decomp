// ZBoid constructor -- 0x004F5560 -- construct the base (0x0047BAD0), the embedded member at +0x2C9 (0x00503C40), then set the vtable and the default field values.
//
//   ZBoid* __thiscall ZBoid_ctor(ZBoid* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (MOV EAX,ESI before the single RET)
//
//   0x0047BAD0(this, a1, a2, a3)                    (__thiscall, RET 12, base constructor; result unused)
//   0x00503C40(this + 0x2C9)                        (__thiscall, no stack args, RET 0: member constructor; result unused)
//   this+0x000 = 0x654CA8 (vtable)   +0x173 = 30.0f (0x41F00000)   +0x1D1 = 400.0f (0x43C80000)   +0x1D5 = 270.0f (0x43870000)
//   f = 0x00411740(0x4016CBE4)                      (__stdcall, RET 4: FLD float [esp+4]; FCOS; result in ST0 = cos(3*pi/4))   +0x1D9 = (float)f  (FSTP m32 straight from ST0)
//   then (in this order, after the FCOS call): +0x126 byte 0, +0x111 0, +0x1ED 0, +0x1FD 0, +0x1C0 byte 0, +0x1C1 0, +0x1C5 0, +0x1DD 0, +0x1E9 0, +0x201 0, +0x209 0, +0x20D 0,
//   +0x211 0, +0x221 0, +0x241 0, +0x261 0, +0x269 0, +0x27D 0, +0x281 0, +0x285 0, +0x299 0, +0x1C9 0, +0x1CD 0, +0x125 byte 1, +0x1F9 = 100.0f (0x42C80000), +0x109 = +0x1F5 = 50.0f
//   (0x42480000), +0x1A7 = +0x1AB = +0x1AF = 1.0f (0x3F800000), +0x1B3 0, +0x1B7 0, +0x1BB 0, +0x215 0, +0x219 0, +0x21D 0, +0x19B 0, +0x19F 0, +0x1A3 0, +0x54 = this+0x2C9, +0x1BF byte 0.
//
// All stores are plain writes (dwords at odd offsets: the structure is packed); everything the original stores before the FCOS call is stored before it here too (a callee that
// writes the object between the calls is therefore seen identically). EAX at the RET: `this` (ESI), a full 32-bit value. The callee results are not used.
//
// NOT reproduced (not observable unless an exception propagates out of 0x0047BAD0 / 0x00503C40): the MSVC 6 SEH frame (push -1 / push 0x632B18 / fs:[0] chain), including the
// trylevel store after the base constructor. The lab could not check what the unwinder would do if a callee threw. The FPU: FSTP m32 of the FCOS result is done through a float
// return of callStd<float> (single rounding from ST0, checked with an 80-bit mock result in the lab).
// Verified in the function lab (tests/lab/ZBoid_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZBoid_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<void>(0x0047BAD0, self, a1, a2, a3);
    uint8_t* const member = static_cast<uint8_t*>(self) + 0x2C9;
    h2::callThis<void>(0x00503C40, member);
    wr<uint32_t>(self, 0x000, 0x00654CA8u);
    wr<uint32_t>(self, 0x173, 0x41F00000u);
    wr<uint32_t>(self, 0x1D1, 0x43C80000u);
    wr<uint32_t>(self, 0x1D5, 0x43870000u);
    const float f = h2::callStd<float>(0x00411740, 0x4016CBE4u);
    wr<float>(self, 0x1D9, f);
    wr<uint8_t>(self, 0x126, 0);
    wr<uint32_t>(self, 0x111, 0);
    wr<uint32_t>(self, 0x1ED, 0);
    wr<uint32_t>(self, 0x1FD, 0);
    wr<uint8_t>(self, 0x1C0, 0);
    wr<uint32_t>(self, 0x1C1, 0);
    wr<uint32_t>(self, 0x1C5, 0);
    wr<uint32_t>(self, 0x1DD, 0);
    wr<uint32_t>(self, 0x1E9, 0);
    wr<uint32_t>(self, 0x201, 0);
    wr<uint32_t>(self, 0x209, 0);
    wr<uint32_t>(self, 0x20D, 0);
    wr<uint32_t>(self, 0x211, 0);
    wr<uint32_t>(self, 0x221, 0);
    wr<uint32_t>(self, 0x241, 0);
    wr<uint32_t>(self, 0x261, 0);
    wr<uint32_t>(self, 0x269, 0);
    wr<uint32_t>(self, 0x27D, 0);
    wr<uint32_t>(self, 0x281, 0);
    wr<uint32_t>(self, 0x285, 0);
    wr<uint32_t>(self, 0x299, 0);
    wr<uint32_t>(self, 0x1C9, 0);
    wr<uint32_t>(self, 0x1CD, 0);
    wr<uint8_t>(self, 0x125, 1);
    wr<uint32_t>(self, 0x1F9, 0x42C80000u);
    wr<uint32_t>(self, 0x109, 0x42480000u);
    wr<uint32_t>(self, 0x1F5, 0x42480000u);
    wr<uint32_t>(self, 0x1A7, 0x3F800000u);
    wr<uint32_t>(self, 0x1AB, 0x3F800000u);
    wr<uint32_t>(self, 0x1AF, 0x3F800000u);
    wr<uint32_t>(self, 0x1B3, 0);
    wr<uint32_t>(self, 0x1B7, 0);
    wr<uint32_t>(self, 0x1BB, 0);
    wr<uint32_t>(self, 0x215, 0);
    wr<uint32_t>(self, 0x219, 0);
    wr<uint32_t>(self, 0x21D, 0);
    wr<uint32_t>(self, 0x19B, 0);
    wr<uint32_t>(self, 0x19F, 0);
    wr<uint32_t>(self, 0x1A3, 0);
    wr<uint32_t>(self, 0x054, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(member)));
    wr<uint8_t>(self, 0x1BF, 0);
    return self;
}

} // namespace h2::impl
