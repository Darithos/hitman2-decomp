// FUN_00597090 -- 0x00597090 -- vehicle.cpp: Load: reads the vehicle's state fields back from a DBREAD stream (0x0042BDE0 dword, 0x0042BEA0 vector, 0x0042BE20 byte, slot 6 = raw bytes); the two
// geom references are read into temporaries and converted back to pointers through 0x00424330 (engine = [g_pSysInterface+0x98], the global re-read for each) into +0x4F / +0x53.
//
//   uint32_t __thiscall FUN_00597090(void* this, void* stream);   // RET 4; vtable-only (no direct caller)
//
//   stream.R32(&this[4]); stream.RVec(&this[8]); stream.RVec(&this[0x14]); stream.R32(&this[0x20..0x30] step 4); stream.R8(&this[0x34]); stream.R32(&this[0x35]);
//   stream->slot6(&this[0x39], 4); stream->slot6(&this[0x3D], 4);                     // [vtable+0x18], two stack args (the callee 0x0042BDE0 itself calls this slot so: RET 8)
//   stream.R32(&this[0x41]); stream.R32(&this[0x45]); stream.R8(&this[0x49]); stream.R32(&this[0x4A]); stream.R8(&this[0x4E]);
//   stream.R32(&t1); this[0x4F] = 0x00424330(sys+0x98, t1);  stream.R32(&t2); this[0x53] = 0x00424330(sys+0x98, t2);   // `mov ecx,[ecx+4] ; jmp 0x00428470`, one stack arg
//   stream.R32(&this[0x57]), [0x5B], [0x5F], [0x63], [0x67];
//   return (EAX of the last R32 & 0xFFFFFF00) | 1;                                     // `mov al,1`; 0x0042BDE0 ends `mov eax,esi` (= the stream) on its only path
//
// writes own arg slot: the original reads t1 into its own (stream) argument slot [esp+0x10] (thiscall RET 4, callee-pop: invisible to callers) and t2 into the `push ecx` local; here both
// are locals. All direct callees are __thiscall with ONE stack argument (RET 4). receiver unknown slot 6 (the stream; 2 pops as in 0x0042BDE0). Plain C++.
// Verified in the function lab (tests/lab/FUN_00597090.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00597090(void* self, void* /*edx*/, void* stream) {
    uint8_t* const t = (uint8_t*)self;
    auto r32 = [&](void* p) { return h2::callThis<uint32_t>(0x0042BDE0, stream, p); };
    auto r8 = [&](void* p) { h2::callThis<uint32_t>(0x0042BE20, stream, p); };
    r32(t + 0x04);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0x08);
    h2::callThis<uint32_t>(0x0042BEA0, stream, t + 0x14);
    for (uint32_t off = 0x20; off <= 0x30; off += 4) r32(t + off);
    r8(t + 0x34);
    r32(t + 0x35);
    h2::vcall<uint32_t>(stream, 6, t + 0x39, 4u);   // [vtable+0x18]
    h2::vcall<uint32_t>(stream, 6, t + 0x3D, 4u);
    r32(t + 0x41);
    r32(t + 0x45);
    r8(t + 0x49);
    r32(t + 0x4A);
    r8(t + 0x4E);
    uint32_t t1 = 0, t2 = 0;
    r32(&t1);
    h2::wr<uint32_t>(t, 0x4F, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), t1));
    r32(&t2);
    h2::wr<uint32_t>(t, 0x53, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), t2));
    r32(t + 0x57);
    r32(t + 0x5B);
    r32(t + 0x5F);
    r32(t + 0x63);
    const uint32_t r = r32(t + 0x67);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
