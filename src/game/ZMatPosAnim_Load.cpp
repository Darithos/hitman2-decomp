// ZMatPosAnim_Load -- 0x004B5CB0 -- zmatposanim.cpp: Load(ZSaveGame&): clear flag bit 6 of [this+8] and read the state from the stream into the fields ZMatPosAnim_Save writes (readers get the destination ADDRESS):
// 12-byte vector this+0x89 (0x0042BEA0), 36-byte matrix this+0x95 (0x0042BEE0), bytes this+0xB9 / 0xBA / 0xBB (0x0042BE20), word this+0x87 (0x0042BDA0), matrix this+0xBD (0x0042BEE0), dwords this+0xE1 / 0xE5
// (0x0042BDE0), byte this+0xBC (0x0042BE20), dword this+0xE9 (0x0042BDE0). Then k = this[0x6E]->vf20(0x4B455953) (+0x50, ONE argument), 0x005CABF0(this+0x72, k) (thiscall, one argument, RET 4),
// 0x005CAA20(this+0x72, stream) (thiscall, one argument, RET 4) and 0x004B5D90(this) (thiscall, no stack argument, plain RET).
//
//   uint32_t __thiscall ZMatPosAnim_Load(void* this, void* stream);      // RET 4; EAX = (0x004B5D90 result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
// receiver unknown slot 20 (this[0x6E]; pops 1). Every reader is __thiscall on the stream with one stack argument (the destination address), RET 4.
// Verified in the function lab (tests/lab/ZMatPosAnim_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMatPosAnim_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto at = [&](uintptr_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + off)); };
    auto rd = [&](uintptr_t fn, uintptr_t off) { return h2::callThis<uint32_t>(fn, stream, at(off)); };
    rd(0x0042BEA0, 0x89);
    rd(0x0042BEE0, 0x95);
    rd(0x0042BE20, 0xB9);
    rd(0x0042BE20, 0xBA);
    rd(0x0042BE20, 0xBB);
    rd(0x0042BDA0, 0x87);
    rd(0x0042BEE0, 0xBD);
    rd(0x0042BDE0, 0xE1);
    rd(0x0042BDE0, 0xE5);
    rd(0x0042BE20, 0xBC);
    rd(0x0042BDE0, 0xE9);
    const uint32_t k = h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 20, 0x4B455953u);
    h2::callThis<uint32_t>(0x005CABF0, static_cast<uint8_t*>(self) + 0x72, k);
    h2::callThis<uint32_t>(0x005CAA20, static_cast<uint8_t*>(self) + 0x72, reinterpret_cast<uintptr_t>(stream));
    const uint32_t last = h2::callThis<uint32_t>(0x004B5D90, self);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl