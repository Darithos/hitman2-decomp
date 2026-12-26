// ZSoundRandomVolume_Save -- 0x004A4260 -- soundcontrol.cpp: Save(ZSaveGame&): clear flag bit 6 of [this+8], write the dwords this+0x72 / 0x76 / 0xA3 / 0x7A / 0x7E .. 0x9E (step 4) and the byte this+0xA2 as VALUES through the stream operators (0x0042BDC0 dword, 0x0042BE00 zero-extended byte). The dword at 0x9E is pushed through a `push ecx ; mov eax,esp ; mov [eax],ecx` shape (the same value pushed as the others).
//
//   uint32_t __thiscall ZSoundRandomVolume_Save(void* this, void* stream);      // RET 4; EAX = (last stream-operator result & 0xFFFFFF00) | 1 (`mov al,1` after the last call)
//
// Every stream operator is __thiscall on the stream with one stack argument, RET 4, and writes all of EAX (no preload thunk needed); the fields sit at odd, packed offsets (h2::rd / h2::wr). The receiver of every call is the stream argument.
// Verified in the function lab (tests/lab/ZSoundRandomVolume_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundRandomVolume_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto I = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, off)); };
    auto B = [&](uintptr_t off) { return h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, off))); };
    I(0x72);
    I(0x76);
    I(0xA3);
    I(0x7A);
    I(0x7E);
    I(0x82);
    I(0x86);
    I(0x8A);
    I(0x8E);
    I(0x92);
    I(0x96);
    I(0x9A);
    I(0x9E);
    const uint32_t last = B(0xA2);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
