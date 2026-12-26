// ZEventRelay_Load -- 0x004D4F00 (hm2events.cpp) -- reader ("Load") of an event-relay object: clears flag 0x40 of this+0x08, reads four fields from a ZLoadGame stream and registers a ZMsg.
//
//   uint32_t __thiscall ZEventRelay_Load(void* this, void* stream);   // RET 4; EAX = (result of 0x004206E0 & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this[8] &= ~0x40;
//   stream >> (short*)(this+0x72) >> (short*)(this+0x74)  (0x0042BDA0) ; stream >> (int*)(this+0x78) (0x0042BDE0) ; stream >> (bool*)(this+0x7C) (0x0042BE20)
//   eng = [g_pSysInterface]->0x98;                                           // read once, unchecked
//   r = 0x004206E0(eng, 0x00687EE0, 0, 0x0068B880, 0xA4);                    // RegisterZMsg: __thiscall, RET 0x10 (pushed 0xA4, 0x68B880, 0, 0x687EE0)
//   *(uint16_t*)(this+0x76) = (uint16_t)r;
//   Callee-EAX: 0x004206E0 is an SEH function (first instruction `mov eax,fs:[0]`), the caller's EAX never reaches its ret: a plain call is exact. The stream operators write all of EAX.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read once). Address-of: 0x00687EE0, 0x0068B880.
// Verified in tests/lab/ZEventRelay_Load.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEventRelay_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const o = static_cast<uint8_t*>(self);
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x72);
    h2::callThis<uint32_t>(0x0042BDA0, stream, o + 0x74);
    h2::callThis<uint32_t>(0x0042BDE0, stream, o + 0x78);
    h2::callThis<uint32_t>(0x0042BE20, stream, o + 0x7C);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x004206E0, eng, reinterpret_cast<uint32_t>(h2::gaddr(0x00687EE0)), 0u, reinterpret_cast<uint32_t>(h2::gaddr(0x0068B880)), 0xA4u);
    h2::wr<uint16_t>(self, 0x76, static_cast<uint16_t>(r));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
