// CMAINCAMERACONTROL_Load -- 0x004C6730 -- cameracontrol.cpp: Load: clears flag 0x40 of this+8, reads the camera-control state from a DBREAD stream (0x0042BDE0 dword, 0x0042BE20 byte,
// 0x0042BDA0 word, 0x0042C010 string/buffer, slot 6 = 0x10 raw bytes), clears +0x9D and +0xAD, notifies the config object [g_pSysInterface+0x1704] (slot 3) and re-reads the settings (0x004C61C0).
//
//   uint32_t __thiscall CMAINCAMERACONTROL_Load(void* this, void* stream);   // RET 4; vtable-only
//
//   this[8] &= ~0x40;  R32(&this[0x72]); R8(&this[0x76]); R8(&this[0x77]); stream->slot6(&this[0x78], 0x10);   // [vtable+0x18], two stack args
//   R32(&this[0x88]); R8(&this[0x92]); R32(&this[0x93]); R32(&this[0x97]); this[0x9D] = 0; R32(&this[0xA1]);
//   R16(&this[0xA5]), (&this[0xA7]), (&this[0xA9]), (&this[0xAB]); RBuf(&this[0xC1]); R32(&this[0x16D]), [0x171], [0x177], [0x17B], [0x17F];
//   this[0xAD] = 0;  [sys+0x1704]->slot3(0x006AE18C, 0x00684D4C, 0);             // [vtable+0xC], THREE pops (the epilogue pops the saved registers right after: nothing is left over)
//   return (0x004C61C0(this) & 0xFFFFFF00) | 1;                                   // plain-RET thiscall; `mov al,1` over its EAX
//
// EAX bits 8..31 = 0x004C61C0's EAX: its first instruction is `mov eax,[0x006A8C64]` and its only RET follows the result of 0x004206E0, so it never hands back the EAX it was called with
// (the original's EAX at the call does not matter). All direct stream callees are __thiscall with ONE stack argument (RET 4). receiver unknown slot 6 (stream) / slot 3 (config object). Plain C++.
// Verified in the function lab (tests/lab/CMAINCAMERACONTROL_Load.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CMAINCAMERACONTROL_Load(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = (uint8_t*)self;
    auto r32 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDE0, stream, t + off); };
    auto r8 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE20, stream, t + off); };
    auto r16 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDA0, stream, t + off); };
    h2::wr<uint32_t>(t, 8, h2::rd<uint32_t>(t, 8) & 0xFFFFFFBFu);
    r32(0x72);
    r8(0x76);
    r8(0x77);
    h2::vcall<uint32_t>(stream, 6, t + 0x78, 0x10u);   // [vtable+0x18]
    r32(0x88);
    r8(0x92);
    r32(0x93);
    r32(0x97);
    h2::wr<uint32_t>(t, 0x9D, 0u);
    r32(0xA1);
    r16(0xA5);
    r16(0xA7);
    r16(0xA9);
    r16(0xAB);
    h2::callThis<uint32_t>(0x0042C010, stream, t + 0xC1);
    r32(0x16D);
    r32(0x171);
    r32(0x177);
    r32(0x17B);
    r32(0x17F);
    h2::wr<uint32_t>(t, 0xAD, 0u);
    void* const cfg = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    h2::vcall<uint32_t>(cfg, 3, h2::gaddr(0x006AE18C), h2::gaddr(0x00684D4C), 0u);   // [vtable+0xC]
    return (h2::callThis<uint32_t>(0x004C61C0, self) & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
