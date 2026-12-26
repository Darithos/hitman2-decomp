// ZSoundSegment_Load -- 0x004A8540 -- soundcontrol.cpp: Load(ZSaveGame&): clear flag bit 6 of [this+8], read this+0x72 (dword), 0x76 / 0x78 (words, 0x0042BDA0), 0x7A .. 0x7E (bytes, 0x0042BE20), seven dwords this+0x7F / 0x83 / 0x87 / 0x8B / 0x8F / 0x93 / 0x97 and the bytes 0x9B / 0x9C / 0x9D, each through the stream reader with the destination ADDRESS.
//
//   uint32_t __thiscall ZSoundSegment_Load(void* this, void* stream);      // RET 4; EAX = (last stream-reader result & 0xFFFFFF00) | 1 (`mov al,1` after the last call)
//
// Every stream operator is __thiscall on the stream with one stack argument, RET 4, and writes all of EAX (no preload thunk needed); the fields sit at odd, packed offsets (h2::rd / h2::wr). The receiver of every call is the stream argument.
// Verified in the function lab (tests/lab/ZSoundSegment_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundSegment_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto rd = [&](uintptr_t fn, void* dst) { return h2::callThis<uint32_t>(fn, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dst))); };
    auto at = [&](uintptr_t off) -> void* { return static_cast<uint8_t*>(self) + off; };
    rd(0x0042BDE0, at(0x72));
    rd(0x0042BDA0, at(0x76));
    rd(0x0042BDA0, at(0x78));
    rd(0x0042BE20, at(0x7A));
    rd(0x0042BE20, at(0x7B));
    rd(0x0042BE20, at(0x7C));
    rd(0x0042BE20, at(0x7D));
    rd(0x0042BE20, at(0x7E));
    rd(0x0042BDE0, at(0x7F));
    rd(0x0042BDE0, at(0x83));
    rd(0x0042BDE0, at(0x87));
    rd(0x0042BDE0, at(0x8B));
    rd(0x0042BDE0, at(0x8F));
    rd(0x0042BDE0, at(0x93));
    rd(0x0042BDE0, at(0x97));
    rd(0x0042BE20, at(0x9B));
    rd(0x0042BE20, at(0x9C));
    const uint32_t last = rd(0x0042BE20, at(0x9D));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
