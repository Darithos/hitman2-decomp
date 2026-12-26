// ZAttachGeomToBone::Save -- 0x004B2A50 -- (zattachgeomtobone.cpp) save-game writer: clear flag 0x40 of this+8, then write the bone reference and the attach fields to the stream.
//
//   uint32_t __thiscall ZAttachGeomToBone_Save(void* this, void* stream);    // RET 4; EAX = (result of the last stream write & 0xFFFFFF00) | 1
//
//   bone = this[0x83];                                       // unaligned dword, read BEFORE the flag is cleared
//   this[8] &= 0xFFFFFFBF;
//   r = 0x00424310([g_pSysInterface+0x98], bone);            // thiscall, one stack argument (a tail `jmp 0x004283E0`), the result is the value written first
//   0x0042BDC0(stream, r);                                   // stream.WriteDword(value)   (RET 4; it returns its ECX = the stream in full on every path: `mov eax,esi`)
//   0x0042BE00(stream, (uint8_t) this[0x82]);                // WriteByte (zero-extended byte)
//   0x0042BDC0(stream, this[0x76]);  0x0042BDC0(stream, this[0x7A]);  0x0042BDC0(stream, this[0x7E]);
//   0x0042BD80(stream, (uint16_t) this[0x72]);  last = 0x0042BD80(stream, (uint16_t) this[0x74]);       // WriteWord
//   return (last & 0xFFFFFF00) | 1;                          // `mov al,1`
//
// Callee-EAX: the five stream writers 0x0042BD80 / 0x0042BDC0 / 0x0042BE00 end in `mov eax,esi` (full EAX on every path, checked in their asm), so plain calls are right.
// Global: g_pSysInterface 0x006A8C64 (pointer, read once after the flag store). Verified in the function lab (tests/lab/ZAttachGeomToBone_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAttachGeomToBone_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t bone = h2::rd<uint32_t>(self, 0x83);
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, bone);
    h2::callThis<uint32_t>(0x0042BDC0, stream, r);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x82)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
