// FUN_0048d500 -- 0x0048D500 -- checkinside.cpp: Save(ZSaveGame&) of a CCheckInside-family class: clear flag bit 6 of [this+8] and write the object's state to the save stream, each field as a
// VALUE through the stream's operator<<: two dwords (this+0x72 / 0x76), two words (this+0x7A / 0x7C) and five bytes (this+0x7F / 0x80 / 0x81 / 0x88 / 0x7E).
//
//   uint32_t __thiscall FUN_0048d500(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;
//   0x0042BDC0(stream, dword[this+0x72]);  0x0042BDC0(stream, dword[this+0x76]);                         // RET 4, __thiscall on the stream, `mov eax,esi` (the stream)
//   0x0042BD80(stream, word[this+0x7A]);   0x0042BD80(stream, word[this+0x7C]);                          // zero-extended words
//   0x0042BE00(stream, byte[this+0x7F]);   ... byte[0x80], byte[0x81], byte[0x88], byte[0x7E]            // zero-extended bytes
//
// Each value is loaded right before its call. The operator<< variants all end in `mov eax,esi`, so the last result's upper 24 bits reach EAX; they write all of EAX whatever EAX they are
// entered with, so no preload thunk is needed. Same shape as ZVertAnim_Save (wave syb).
// Verified in the function lab (tests/lab/FUN_0048d500.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048d500(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7A)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x7C)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7F)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x80)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x81)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x88)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7E)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
