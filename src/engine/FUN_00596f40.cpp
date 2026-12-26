// FUN_00596f40 -- 0x00596F40 -- vehicle.cpp: Save: writes the vehicle's state fields to a DBWRITE stream (0x0042BDC0 dword, 0x0042BE80 vector, 0x0042BE00 byte, slot 4 = raw bytes), the two
// geom fields +0x4F / +0x53 converted to references through 0x00424310 (engine = [g_pSysInterface+0x98], the global re-read for each).
//
//   uint32_t __thiscall FUN_00596f40(void* this, void* stream);   // RET 4; vtable-only (no direct caller)
//
//   stream.W32(this[4]); stream.WVec(&this[8]); stream.WVec(&this[0x14]); stream.W32(this[0x20], [0x24], [0x28], [0x2C], [0x30]); stream.W8((uint8)this[0x34]); stream.W32(this[0x35]);
//   stream->slot4(&this[0x39], 4); stream->slot4(&this[0x3D], 4);                     // [vtable+0x10], two stack args (the callee 0x0042BDC0 itself calls this slot so: RET 8)
//   stream.W32(this[0x41]); stream.W32(this[0x45]); stream.W8(this[0x49]); stream.W32(this[0x4A]); stream.W8(this[0x4E]);
//   stream.W32(0x00424310(sys+0x98, this[0x4F])); stream.W32(0x00424310(sys+0x98, this[0x53]));   // 0x00424310: `mov ecx,[ecx+4] ; jmp 0x004283E0`, one stack arg
//   stream.W32(this[0x57], [0x5B], [0x5F], [0x63], [0x67]);
//   return (EAX of the last W32 & 0xFFFFFF00) | 1;                                     // `mov al,1`; 0x0042BDC0 ends `mov eax,esi` (= the stream) on its only path, so EAX bits 8..31 = stream
//
// All direct callees are __thiscall with ONE stack argument (RET 4, read from their asm). receiver unknown slot 4 (the stream; 2 pops as in 0x0042BDC0). Plain C++.
// Verified in the function lab (tests/lab/FUN_00596f40.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596f40(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = (uint8_t*)self;
    auto w32 = [&](uint32_t v) { return h2::callThis<uint32_t>(0x0042BDC0, stream, v); };
    auto w8 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BE00, stream, (uint32_t)h2::rd<uint8_t>(t, off)); };
    w32(h2::rd<uint32_t>(t, 0x04));
    h2::callThis<uint32_t>(0x0042BE80, stream, t + 0x08);
    h2::callThis<uint32_t>(0x0042BE80, stream, t + 0x14);
    for (uint32_t off = 0x20; off <= 0x30; off += 4) w32(h2::rd<uint32_t>(t, off));
    w8(0x34);
    w32(h2::rd<uint32_t>(t, 0x35));
    h2::vcall<uint32_t>(stream, 4, t + 0x39, 4u);   // [vtable+0x10]
    h2::vcall<uint32_t>(stream, 4, t + 0x3D, 4u);
    w32(h2::rd<uint32_t>(t, 0x41));
    w32(h2::rd<uint32_t>(t, 0x45));
    w8(0x49);
    w32(h2::rd<uint32_t>(t, 0x4A));
    w8(0x4E);
    {
        const uint32_t v = h2::rd<uint32_t>(t, 0x4F);
        w32(h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    {
        const uint32_t v = h2::rd<uint32_t>(t, 0x53);
        w32(h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), v));
    }
    w32(h2::rd<uint32_t>(t, 0x57));
    w32(h2::rd<uint32_t>(t, 0x5B));
    w32(h2::rd<uint32_t>(t, 0x5F));
    w32(h2::rd<uint32_t>(t, 0x63));
    const uint32_t r = w32(h2::rd<uint32_t>(t, 0x67));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
