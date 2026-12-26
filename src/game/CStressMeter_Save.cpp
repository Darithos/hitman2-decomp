// CStressMeter_Save -- 0x00560290 -- stressmeter.cpp: write the stress meter's persistent fields to a save stream.
//
//   uint32_t __thiscall CStressMeter_Save(void* this, void* stream);     // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40;                                  (first)
//   I(v) = 0x0042BDC0(stream, v)   ZSaveGame::operator<<(int),  __thiscall, RET 4, returns the stream (`mov eax,esi`, a full EAX)
//   B(v) = 0x0042BE00(stream, v)   ZSaveGame::operator<<(bool), __thiscall, RET 4 (the byte is pushed zero-extended)
//   I([+0x8E]) I([+0x92]) I([+0x96]) I([+0x9A]) I([+0x9E]) I([+0xA2]) I([+0xCE]) I([+0xD2]) B(byte[+0xDA]) B(byte[+0xDB])
//   I([+0xCE]) I([+0xD2]) I([+0xD6]) B(byte[+0xDA]) I([+0x92]) I([+0xE6]) B(byte[+0xEA]) I([+0xEB]) I([+0xEF])
//   return true;
// Each field is read right before its own call (the stream calls are mocked to rewrite the object in the lab). The last field goes through a pushed local (`push ecx ; mov ecx,[esi+0xEF] ; mov eax,esp ;
// mov [eax],ecx`), the same as `push [esi+0xEF]`. The original ends `mov al,1`: only AL is written, so bits 8..31 are the last I() result (a full EAX: the stream): returned as uint32_t, not bool.
// Direct callees only (no virtual call). Verified in tests/lab/CStressMeter_Save.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CStressMeter_Save(void* self, void* /*edx*/, void* stream) {
    uint32_t last = 0;
    auto I = [&](uint32_t off) { last = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto B = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, off))); };

    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    I(0x8E); I(0x92); I(0x96); I(0x9A); I(0x9E); I(0xA2); I(0xCE); I(0xD2);
    B(0xDA); B(0xDB);
    I(0xCE); I(0xD2); I(0xD6);
    B(0xDA);
    I(0x92); I(0xE6);
    B(0xEA);
    I(0xEB); I(0xEF);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
