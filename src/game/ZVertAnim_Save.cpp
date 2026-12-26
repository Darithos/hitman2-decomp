// ZVertAnim_Save -- 0x004B8A40 -- ZVertAnim::Save(ZSaveGame&) (zvertanim.cpp): clear flag bit 6 of [this+8] and write the animation's state to the save stream, the mirror of ZVertAnim_Load: a word
// (this+0x72), four bytes (this+0x89..0x8C), two dwords (this+0x80 / 0x84), a byte (this+0x8D) and a dword (this+0x74), each as a VALUE through the stream's operator<<.
//
//   uint32_t __thiscall ZVertAnim_Save(void* this, void* stream);      // RET 4; EAX = (last result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
//   [this+8] &= ~0x40;
//   0x0042BD80(stream, zero-extended word[this+0x72]);  0x0042BE00(stream, zero-extended byte[this+0x89 / 0x8A / 0x8B / 0x8C]);  0x0042BDC0(stream, dword[this+0x80]);
//   0x0042BDC0(stream, dword[this+0x84]);  0x0042BE00(stream, byte[this+0x8D]);  0x0042BDC0(stream, dword[this+0x74])       // all RET 4 __thiscall on the stream, `mov eax,esi`
//
// Each value is loaded right before its call (`xor ecx,ecx ; mov cl,[..]` zero-extends the byte / word; the dword at this+0x80 goes through the slot of a junk `push ecx` the original overwrites
// by hand: same value pushed). The operator<< variants end in `mov eax,esi` (the stream), so the last result's upper 24 bits reach EAX with no preload thunk. PS2 twin (ZVertAnim::Save, high).
// Verified in the function lab (tests/lab/ZVertAnim_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZVertAnim_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x89)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x8A)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x8B)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x8C)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x80));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x8D)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x74));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
