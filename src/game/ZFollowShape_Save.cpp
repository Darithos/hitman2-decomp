// ZFollowShape_Save -- 0x0049BE60 -- ZFollowShape::Save(ZSaveGame*) (eventsbase.cpp): clear bit 0x40 of the flags dword at this+8, then write four values to the save stream.
//
//   uint32_t __thiscall ZFollowShape_Save(void* this, void* stream);       // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->8 &= ~0x40;                                          // read, written before the first call
//   0x0042BDC0(stream, this->0x84);                            // stream << dword  (__thiscall on the stream, ONE stack argument = the value, RET 4; the callee writes EAX = its ECX on its only path)
//   0x0042BE00(stream, (uint8_t)this->0x90);                   // stream << byte   (ONE stack argument, the byte zero-extended, RET 4; `xor ecx,ecx ; mov cl,[esi+0x90]`)
//   0x0042BDC0(stream, *(uint32_t*)(this + 0x91));             // unaligned dword
//   0x0042BDC0(stream, this->0x76);                            // the value is stored into a pushed stack slot first (`push ecx ; mov eax,esp ; mov [eax],ecx`): still one stack argument
//   return (r & 0xFFFFFF00) | 1;
//
// EAX AT THE RET: `mov al,1` after the last call, so bits 8..31 are the last stream call's result. 0x0042BDC0 / 0x0042BE00 end in `mov eax,esi` (their ECX) on their only path (read in the
// asm: the virtual write call inside them is followed by that mov), so a plain call returns the full EAX. Verified in the function lab (tests/lab/ZFollowShape_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZFollowShape_Save(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x84));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x90)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x91));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x76));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
