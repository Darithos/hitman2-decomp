// ZDiscoMove_Init -- 0x004ADFD0 -- stdrouts.cpp: initialise a disco-style mover from a property reader: nine floats (the first six scaled by a .rdata constant), a flag, a dword, zeroed
// state, and a copy of a 3-float position taken from the owner's transform.
//
//   uint32_t __thiscall ZDiscoMove_Init(void* this, uint32_t a1, void* reader);   // RET 8; a1 (the first stack argument) is never read, the reader is the SECOND one ([esp+0x18] after four pushes)
//
//   k = float at 0x00640838 (.rdata, read for real);  all reader calls are __thiscall on the reader, no stack arguments, RET 0, each writes EAX / ST0 at its start:
//   [this+0x96] = rf()*k;  [this+0x9A] = rf()*k;  [this+0x9E] = 0;  [this+0xA2] = rf()*k;  [this+0xA6] = rf()*k;  [this+0xAA] = 0;  [this+0xAE] = rf()*k;  [this+0xB2] = rf()*k;  [this+0xB6] = 0;
//   [this+0xBA] = rf();  [this+0xBE] = rf();  [this+0xC2] = rf();   (rf = 0x005C1240: float in ST0)
//   n = ri3()  (0x005C1330);  [this+0xC7] = ri()  (0x005C1430);  byte [this+0xC6] = (n != 0);
//   [this+0x72 .. 0x92 step 4] = 0 (nine dwords);  p = [[this+0x6E] + 8] + 0x24;  [this+0xD7] = [p], [this+0xDB] = [p+4], [this+0xDF] = [p+8];  [this+0xD3] = [this+0xCF] = [this+0xCB] = 0.
//   EAX at the RET = p (the last EAX write: `add eax,0x24`): returned in full.
// x87: every `fmul` / `fstp` is the compiler's FLD / FMUL / FSTP of a float product (exact in a double, so the 24- and 53-bit precision controls agree); no x87 compare or status word is involved.
// Convention from the asm only (ECX = this first; RET 8); no direct caller checked; the offsets are odd (packed record). pad: none.
// Verified in the function lab (tests/lab/ZDiscoMove_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZDiscoMove_Init(void* self, void* /*edx*/, uint32_t /*a1*/, void* reader) {
    const float k = h2::g<float>(0x00640838);
    h2::wr<float>(self, 0x96, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<float>(self, 0x9A, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<uint32_t>(self, 0x9E, 0);
    h2::wr<float>(self, 0xA2, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<float>(self, 0xA6, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<uint32_t>(self, 0xAA, 0);
    h2::wr<float>(self, 0xAE, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<float>(self, 0xB2, h2::callThis<float>(0x005C1240, reader) * k);
    h2::wr<uint32_t>(self, 0xB6, 0);
    h2::wr<float>(self, 0xBA, h2::callThis<float>(0x005C1240, reader));
    h2::wr<float>(self, 0xBE, h2::callThis<float>(0x005C1240, reader));
    h2::wr<float>(self, 0xC2, h2::callThis<float>(0x005C1240, reader));
    const uint32_t n = h2::callThis<uint32_t>(0x005C1330, reader);
    h2::wr<uint32_t>(self, 0xC7, h2::callThis<uint32_t>(0x005C1430, reader));
    h2::wr<uint8_t>(self, 0xC6, n != 0 ? 1 : 0);
    for (uint32_t off = 0x72; off <= 0x92; off += 4) h2::wr<uint32_t>(self, off, 0);
    uint8_t* const p = static_cast<uint8_t*>(h2::rdp(h2::rdp(self, 0x6E), 8)) + 0x24;
    h2::wr<uint32_t>(self, 0xD7, h2::rd<uint32_t>(p, 0));
    h2::wr<uint32_t>(self, 0xDB, h2::rd<uint32_t>(p, 4));
    h2::wr<uint32_t>(self, 0xDF, h2::rd<uint32_t>(p, 8));
    h2::wr<uint32_t>(self, 0xD3, 0);
    h2::wr<uint32_t>(self, 0xCF, 0);
    h2::wr<uint32_t>(self, 0xCB, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
