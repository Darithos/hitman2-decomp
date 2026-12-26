// ZHM2LookAroundCam_Save -- 0x004EE7F0 -- hm2lookaroundcam.cpp: write the look-around camera's persistent fields to a save stream (after the base class's save 0x004EAB30).
//
//   uint32_t __thiscall ZHM2LookAroundCam_Save(void* this, void* stream);     // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
//   0x004EAB30(this, stream)          base Save, __thiscall RET 4 (result ignored)
//   I(v) = 0x0042BDC0(stream, v)      ZSaveGame::operator<<(int),  __thiscall, RET 4, returns the stream (`mov eax,esi`, a full EAX)
//   B(v) = 0x0042BE00(stream, v)      ZSaveGame::operator<<(bool), __thiscall, RET 4 (the byte is pushed zero-extended)
//   P(p) = 0x0042BE80(stream, p)      __thiscall, RET 4, takes the address of a field (this+0x1E4 / this+0x20D)
//   I(+1A4) I(+1A8) B(+1A1) B(+1A2) B(+1A1) B(+1A2) B(+1A3) I(+1AC) I(+1B0) P(+1E4) I(+1F0) I(+1F4) I(+1F8) I(+1FC) B(+200) I(+201) I(+205) I(+209) P(+20D)
//   I(+219) I(+21D) B(+225) B(+226) B(+227) I(+221);  return true;
// Each field is read right before its own call. The original ends `mov al,1`: only AL is written, so bits 8..31 are the last I() result (a full EAX: the stream): returned as uint32_t, not bool.
// Direct callees only (no virtual call). Verified in tests/lab/ZHM2LookAroundCam_Save.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2LookAroundCam_Save(void* self, void* /*edx*/, void* stream) {
    uint32_t last = 0;
    auto I = [&](uint32_t off) { last = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto B = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, off))); };
    auto P = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint8_t*>(self) + off); };

    h2::callThis<uint32_t>(0x004EAB30, self, stream);
    I(0x1A4); I(0x1A8);
    B(0x1A1); B(0x1A2); B(0x1A1); B(0x1A2); B(0x1A3);
    I(0x1AC); I(0x1B0);
    P(0x1E4);
    I(0x1F0); I(0x1F4); I(0x1F8); I(0x1FC);
    B(0x200);
    I(0x201); I(0x205); I(0x209);
    P(0x20D);
    I(0x219); I(0x21D);
    B(0x225); B(0x226); B(0x227);
    I(0x221);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
