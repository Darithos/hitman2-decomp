// ZGeomSpawn::ReadInput -- 0x004B4CC0 -- (zgeomspawn.cpp, called from 0x004B7A5F's family) read the spawn parameters from the stream into this+0x72 .. 0xA4. (x87: two float results are stored with FSTP)
//
//   uint32_t __thiscall ZGeomSpawn_ReadInput(void* this, void* stream);   // RET 4; EAX = the result of the last 0x005C0C30 call (it starts with `xor eax,eax`: always a full EAX)
//
//   this[0x72] = 0x005C1430(stream);                 // each reader: __thiscall on the stream, no stack argument, plain RET
//   this[0x76] = 0x005C1330(stream);
//   (uint16_t) this[0x7A] = 0x005C1530(stream);      // `mov word ptr [esi+0x7A],ax`
//   (float) this[0x7C] = 0x005C1240(stream);         // float result in ST0, stored with `fstp dword ptr [esi+0x7C]`
//   (float) this[0x80] = 0x005C1240(stream);
//   0x005C1330(stream);                              // result discarded
//   (uint8_t) this[0xA4] = (0x005C1330(stream) != 0);   // `test eax,eax ; setnz al ; mov [esi+0xA4],al`
//   0x005C0C30(stream, &this[0x84]);                 // __thiscall, one pointer argument (RET 4)
//   return 0x005C0C30(stream, &this[0x90]);
//
// x87: the two FSTPs are kept as FSTP stores of the callee's ST0 (callThis<float> + wr<float> compile to `call ; fstp dword ptr [..]`); no compare or float arithmetic is involved. EAX is a plain
// call result (callee-EAX checked in the asm of 0x005C0C30: `xor eax,eax` at its start). Verified in the function lab (tests/lab/ZGeomSpawn_ReadInput.cpp), run at FNLAB_PC=24 and 53. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGeomSpawn_ReadInput(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x72, h2::callThis<uint32_t>(0x005C1430, stream));
    h2::wr<uint32_t>(self, 0x76, h2::callThis<uint32_t>(0x005C1330, stream));
    h2::wr<uint16_t>(self, 0x7A, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, stream)));
    h2::wr<float>(self, 0x7C, h2::callThis<float>(0x005C1240, stream));
    h2::wr<float>(self, 0x80, h2::callThis<float>(0x005C1240, stream));
    h2::callThis<uint32_t>(0x005C1330, stream);
    const uint32_t nz = h2::callThis<uint32_t>(0x005C1330, stream);
    h2::wr<uint8_t>(self, 0xA4, nz != 0u ? 1u : 0u);
    h2::callThis<uint32_t>(0x005C0C30, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0x84)));
    return h2::callThis<uint32_t>(0x005C0C30, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0x90)));
}

} // namespace h2::impl
