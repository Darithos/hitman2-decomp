// ZSIGTE_Save -- 0x004A2ED0 -- sigtecon.cpp: Save(ZSaveGame&): clear flag bit 6 of [this+8] and write the state to the stream, every field as a VALUE through the stream operators (all offsets are packed, odd):
// dwords this+0x74 / 0x85 / 0x89 / 0x8D / 0x9F, the byte this+0x84, three 12-byte vectors by POINTER (this+0xA7 / 0xB5 / 0xC1 through 0x0042BE80), dwords 0xE5 / 0xE9 / 0xED / 0xF3, the byte 0xFB, dwords 0xFC / 0x7C.
//
//   uint32_t __thiscall ZSIGTE_Save(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   0x0042BDC0(stream, dword)  RET 4 (value);  0x0042BE00(stream, zero-extended byte)  RET 4;  0x0042BE80(stream, POINTER to 12 bytes)  RET 4. Each value is loaded right before its call.
// The operator<< variants write all of EAX, so no preload thunk is needed; the upper 24 bits of the LAST result (the 0x7C dword write) reach EAX.
// Verified in the function lab (tests/lab/ZSIGTE_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSIGTE_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto I = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto B = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, off))); };
    auto F = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + off))); };
    I(0x74);
    B(0x84);
    I(0x85);
    I(0x89);
    I(0x8D);
    I(0x9F);
    F(0xA7);
    F(0xB5);
    F(0xC1);
    I(0xE5);
    I(0xE9);
    I(0xED);
    I(0xF3);
    B(0xFB);
    I(0xFC);
    const uint32_t last = I(0x7C);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl