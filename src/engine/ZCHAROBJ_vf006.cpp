// ZCHAROBJ vtable slot 6 -- 0x004BAF00 -- read a ZCHAROBJ from a property stream: the ZWINOBJ base read (0x004B9980), then four dwords into this+0x98/+0x124/+0x18 and a local,
// a string (allocated by the stream reader) that is turned into a ZString and assigned to the member at this+0xA0 (twice: first from a constant string, then from the stream string),
// the stream string is freed and the geometry reference read from the stream is resolved with 0x00424330 into this+0x120.
//
//   uint32_t __thiscall ZCHAROBJ_vf006(ZCHAROBJ* this, void* stream);                   // RET 4; EAX: see below
//
// ok = 0x004B9980(this, stream)                    (__thiscall, RET 4; ZWINOBJ_vf006)
// if (AL(ok) == 0) return ok;                      // EAX = the callee's whole EAX (its AL is 0). That path is unreachable in the real game: the callee's inner call 0x0043BC30 always
//                                                  // leaves AL = 1, so 0x004B9980 never returns AL = 0; the lab drives it through a mock.
// 0x0042BDE0(stream, this+0x98)                    (__thiscall, RET 4: stream >> int*)
// 0x0042BDE0(stream, &v1)                          (v1 = frame+4: a local dword read from the stream)
// 0x0042BDE0(stream, this+0x124); 0x0042BDE0(stream, this+0x18)
// 0x0042BFA0(stream, &p)                           (__thiscall, RET 4: stream >> char**; p = frame+0, a heap string or 0)
// ZString zs1 (frame+8): 0x005B2980(&zs1, 0x0068AAE4)  (char* ctor; the ADDRESS of the global string constant is passed); 0x005B2B60(this+0xA0, &zs1) (assign); 0x005B28D0(&zs1) (dtor)
// ZString zs2 (frame+0x88): 0x005B2980(&zs2, p); 0x005B2C70(this+0xA0, &zs2); 0x005B28D0(&zs2)
// 0x004029D0(p)                                    (__cdecl, one argument: frees the stream string; p is re-read from the frame)
// r = 0x00424330([[g_pSysInterface]+0x98], v1)     (__thiscall, RET 4; g_pSysInterface read AFTER the free, the callee tail-jumps to 0x00428470 which writes EAX on every path)
// [this+0x120] = r;  return (r & 0xFFFFFF00) | 1   // MOV AL,1 after MOV [ESI+0x120],EAX: bits 8..31 of EAX are the result of 0x00424330
//
// FRAME (R2): the original reserves 0x108 bytes of locals (SUB ESP,0x108): p at +0, v1 at +4, two 0x80-byte ZString objects at +8 and +0x88 (a ZString is a pointer + a 0x7C-byte inline
// buffer); the callees are given addresses inside it, so the frame is modelled as one 0x108-byte block with the same layout. The final `mov [esp+8],0` of the original clears the dead
// local p (never read again) and is not reproduced. The MSVC 6 C++ exception frame (push -1 / handler / fs:[0], the try-level stores) is NOT reproduced: it is not observable.
// Callee-EAX: 0x00424330 (-> 0x00428470) writes EAX fully on every path (checked in the asm); 0x004B9980 only matters on the unreachable AL=0 path (EAX passed through).
// Verified in the function lab (tests/lab/ZCHAROBJ_vf006.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_vf006(void* self, void* /*edx*/, void* stream) {
    alignas(4) uint8_t frame[0x108];
    uint8_t* const sp = static_cast<uint8_t*>(self);
    uint8_t* const fr = frame;
    const uint32_t ok = h2::callThis<uint32_t>(0x004B9980, self, stream);
    if ((ok & 0xFFu) == 0u) return ok;
    h2::callThis<void*>(0x0042BDE0, stream, sp + 0x98);
    h2::callThis<void*>(0x0042BDE0, stream, fr + 4);
    h2::callThis<void*>(0x0042BDE0, stream, sp + 0x124);
    h2::callThis<void*>(0x0042BDE0, stream, sp + 0x18);
    h2::callThis<void*>(0x0042BFA0, stream, fr + 0);
    h2::callThis<void*>(0x005B2980, fr + 8, h2::gaddr(0x0068AAE4));
    h2::callThis<void*>(0x005B2B60, sp + 0xA0, fr + 8);
    h2::callThis<void>(0x005B28D0, fr + 8);
    h2::callThis<void*>(0x005B2980, fr + 0x88, rd<uint32_t>(fr, 0));
    h2::callThis<void*>(0x005B2C70, sp + 0xA0, fr + 0x88);
    h2::callThis<void>(0x005B28D0, fr + 0x88);
    h2::callCdecl<void>(0x004029D0, rd<uint32_t>(fr, 0));
    const uint32_t v1 = rd<uint32_t>(fr, 4);
    const void* const sys = h2::gp(0x006A8C64);
    const void* const eng = rdp(sys, 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, v1);
    wr<uint32_t>(self, 0x120, r);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
