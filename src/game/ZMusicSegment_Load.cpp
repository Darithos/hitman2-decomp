// ZMusicSegment_Load -- 0x004A9AF0 -- (soundcontrol.cpp; vtable-only, Load slot, data reference at 0x0064D8BC) read the music segment from a save stream: clear flag bit 0x40, then
// read the fields in file order.
//
//   uint32_t __thiscall ZMusicSegment_Load(void* this, void* stream);   // RET 4; EAX = (result of the last 0x0042BDE0 call & 0xFFFFFF00) | 1 (the original ends `mov al,1`)
//
//   [this+8] &= 0xFFFFFFBF;                                                      // `mov eax,[esi+8] ; and eax,0xffffffbf ; ... mov [esi+8],eax`, before every call
//   R(p) = 0x0042BDE0(stream, p)    ZSaveGame::operator>>(int*):   __thiscall, ONE stack arg = the destination POINTER, RET 4, returns the stream in all of EAX (`mov eax,esi`)
//   B(p) = 0x0042BE20(stream, p)    ZSaveGame::operator>>(byte*):  __thiscall, ONE stack arg = the destination pointer, RET 4, same EAX
//   R(this+0x72); R(this+0x76); R(this+0x7A); R(this+0x7E); B(this+0x82); R(this+0x83); R(this+0x87); R(this+0x8B);
//   return (r & 0xFFFFFF00) | 1;      // r = the result of the last call (R(this+0x8B))
//
// All callee EAX writes are full (`mov eax,esi`), so the plain call result is exact. Verified in the function lab (tests/lab/ZMusicSegment_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMusicSegment_Load(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    auto at = [&](uint32_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self) + off); };
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x72));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x76));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x7A));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x7E));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x82));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x83));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x87));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x8B));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
