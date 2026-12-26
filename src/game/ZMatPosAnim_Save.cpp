// ZMatPosAnim_Save -- 0x004B5BE0 -- zmatposanim.cpp: Save(ZSaveGame&): clear flag bit 6 of [this+8] and write the state through the stream operators (each value loaded right before its call; all offsets are packed, odd):
// the 12-byte vector at this+0x89 (POINTER, 0x0042BE80: the stream writes 12 bytes), the 36-byte matrix at this+0x95 (POINTER, 0x0042BEC0: 36 bytes), bytes this+0xB9 / 0xBA / 0xBB (0x0042BE00, zero-extended), the
// word this+0x87 (0x0042BD80, zero-extended), the 36-byte matrix at this+0xBD (0x0042BEC0), dwords this+0xE1 (a `push ecx ; mov ecx,[..] ; mov eax,esp ; mov [eax],ecx` shape: the same value pushed) / 0xE5 (0x0042BDC0),
// the byte this+0xBC, the dword this+0xE9, then the sub-object at this+0x72: 0x005CA9D0(this+0x72, stream) (thiscall, one argument, RET 4).
//
//   uint32_t __thiscall ZMatPosAnim_Save(void* this, void* stream);      // RET 4; EAX = (0x005CA9D0 result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
// Every stream operator is __thiscall on the stream with one stack argument, RET 4, and writes all of EAX (the real ones return the stream); no preload thunk is needed.
// Verified in the function lab (tests/lab/ZMatPosAnim_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMatPosAnim_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto I = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto B = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, off))); };
    auto P = [&](uintptr_t fn, uintptr_t off) { return h2::callThis<uint32_t>(fn, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + off))); };
    P(0x0042BE80, 0x89);
    P(0x0042BEC0, 0x95);
    B(0xB9);
    B(0xBA);
    B(0xBB);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x87)));
    P(0x0042BEC0, 0xBD);
    I(0xE1);
    I(0xE5);
    B(0xBC);
    I(0xE9);
    const uint32_t last = h2::callThis<uint32_t>(0x005CA9D0, static_cast<uint8_t*>(self) + 0x72, stream);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl