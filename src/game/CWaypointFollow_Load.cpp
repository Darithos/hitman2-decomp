// CWaypointFollow_Load -- 0x0050DAA0 -- waypointfollow.cpp: CWaypointFollow::Load(stream): clears bit 0x40 of [this+0x8], then reads its fields from the
// stream (thiscall readers on the stream, RET 4 each, results ignored): vec3 0x0042BEA0 -> +0x72, 36-byte matrix 0x0042BEE0 -> +0x7E, the embedded
// object 0x0042C010 -> +0xA2, dwords 0x0042BDE0 -> +0x14E / +0x152 / +0x162 / +0x15A / +0x15E, vec3s -> +0x166 / +0x172 / +0x17E / +0x18A, dword ->
// +0x196, a dword mode into a local, bytes 0x0042BE20 -> +0x19E / +0x19F / +0x1A0 / +0x1A1; then [this+0x156] = GeomRefToPtr(this->obj(+0xA2).vf12(
// [this+0x162])) (0x00424330 on [g_pSysInterface+0x98]) and [this+0x19A] = mode for mode 0 / 1 / 2.
//
//   bool __thiscall CWaypointFollow::Load(ZStream* stream);   // RET 4
//
// EAX AT THE RET: mode 1: `mov eax,1`; mode 0 / 2: 1 (`mov al,1` over 0 left by `sub` / `dec`); any other mode: AL = 1 over (mode - 2), the value the
// `dec` chain leaves. The original reads the mode into its own argument slot (writes own arg slot; RET 4, callee-pop); a local here (the reader mock
// sees only the pointer's target). Convention from the asm: ECX = this (moved to ESI), one stack argument, RET 4. receiver unknown slot 12 (+0x30) of
// the object embedded at this+0xA2 (1 argument, from the push and its use). Global 0x006A8C64 (pointer, read once).
// Verified in the function lab (tests/lab/CWaypointFollow_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CWaypointFollow_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* s = static_cast<uint8_t*>(self);
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BEA0, stream, s + 0x72);
    h2::callThis<uint32_t>(0x0042BEE0, stream, s + 0x7E);
    h2::callThis<uint32_t>(0x0042C010, stream, s + 0xA2);
    static const uint32_t dw[] = {0x14E, 0x152, 0x162, 0x15A, 0x15E};
    for (uint32_t off : dw) h2::callThis<uint32_t>(0x0042BDE0, stream, s + off);
    static const uint32_t v3[] = {0x166, 0x172, 0x17E, 0x18A};
    for (uint32_t off : v3) h2::callThis<uint32_t>(0x0042BEA0, stream, s + off);
    h2::callThis<uint32_t>(0x0042BDE0, stream, s + 0x196);
    uint32_t mode = 0;
    h2::callThis<uint32_t>(0x0042BDE0, stream, &mode);
    for (uint32_t off = 0x19E; off <= 0x1A1; ++off) h2::callThis<uint32_t>(0x0042BE20, stream, s + off);
    const uint32_t ref = h2::vcall<uint32_t>(s + 0xA2, 12, rd<uint32_t>(self, 0x162));
    wr<uint32_t>(self, 0x156, h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), ref));
    switch (mode) {
    case 0: wr<uint32_t>(self, 0x19A, 0); return 1u;
    case 1: wr<uint32_t>(self, 0x19A, 1); return 1u;
    case 2: wr<uint32_t>(self, 0x19A, 2); return 1u;
    default: return ((mode - 2u) & 0xFFFFFF00u) | 1u;
    }
}

} // namespace h2::impl
