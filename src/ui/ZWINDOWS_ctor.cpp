// ZWINDOWS_ctor -- 0x004BC890 -- ZWINDOWS constructor: ZWINGROUP base ctor, four embedded sub-object constructors, vtable and flag fields, a 0x108-byte console-command object,
// and two registrations (system interface vf67, scene-com vf24).
//
//   ZWINDOWS* __thiscall ZWINDOWS_ctor(ZWINDOWS* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// thiscall 0x004B9010(this, a1, a2, a3)                          (ZWINGROUP ctor, RET 12; result ignored)
// thiscall 0x005AF5A0(this+0x98, 0x20, 4);  thiscall 0x005AEDD0(this+0xC4, 8, 0);  thiscall 0x005AE590(this+0xEC);  thiscall 0x005AF5A0(this+0x1A0, 4, 0)      (RET 8 / RET 8 / RET 0 / RET 8)
// stores: byte[0x5F6]=0  [0x00]=0x0064FC00 (vtable)  byte[0x5F2]=1  [0x1D4]=0  [0x94]=0x3F800000
// p = cdecl 0x004DFA10(0x108);   r = p ? thiscall 0x005B3510(p, 0x0068AD74, 0x0068AD7C, this+0x1D0) : 0;     (RET 12; ends in MOV EAX,ESI: r = p; the two constants are the ADDRESSES of .data strings)
// this[0x60] = r;
// g_pSysInterface.vf67(r)                                        (vtable +0x10C, one stack arg; g_pSysInterface read once here)
// edi = thiscall 0x00422270(*(g_pSysInterface + 0x98))           (global and field re-read; LEA EAX,[ECX+0x1C4B]: the scene-com sub-object address)
// e  = *(g_pSysInterface + 0x98)                                 (third read of the global chain)
// vt = [edi]                                                     (EBX: the vtable pointer is read BEFORE the next call, as in the original)
// ref = thiscall 0x00424310(e, this)                             (RET 4 = GeomPtrToRef -> 0x004283E0 -> 0x00428370, every path writes all of EAX)
// call [vt + 0x60](edi; 0x0068AD68 (address of a .data string), ref, 0x10)       (vtable slot 24, three stack args, result ignored)
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee results used as arguments (0x005B3510, 0x00422270, 0x00424310) all write the whole of EAX (checked in their
// asm: MOV EAX,ESI / LEA EAX / MOV EAX,EBX / XOR EAX,EAX), so no preload thunk is needed.
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0], the try-level stores, the saved allocation pointer) is not reproduced: it is not observable unless an
// exception propagates.
// Verified in the function lab (tests/lab/ZWINDOWS_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline uint32_t U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINDOWS_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004B9010, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x005AF5A0, t + 0x98, 0x20u, 4u);
    h2::callThis<uint32_t>(0x005AEDD0, t + 0xC4, 8u, 0u);
    h2::callThis<uint32_t>(0x005AE590, t + 0xEC);
    h2::callThis<uint32_t>(0x005AF5A0, t + 0x1A0, 4u, 0u);
    wr<uint8_t>(self, 0x5F6, 0u);
    wr<uint32_t>(self, 0x00, 0x0064FC00u);
    wr<uint8_t>(self, 0x5F2, 1u);
    wr<uint32_t>(self, 0x1D4, 0u);
    wr<uint32_t>(self, 0x94, 0x3F800000u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x108u);
    uint32_t r = 0u;
    if (p != 0u) r = h2::callThis<uint32_t>(0x005B3510, P(p), U(h2::gaddr(0x0068AD74)), U(h2::gaddr(0x0068AD7C)), U(t + 0x1D0));
    wr<uint32_t>(self, 0x60, r);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 67, r);
    const uint32_t edi = h2::callThis<uint32_t>(0x00422270, rdp(h2::gp(0x006A8C64), 0x98));
    const void* const engine = rdp(h2::gp(0x006A8C64), 0x98);
    uint32_t vtOwner = rd<uint32_t>(P(edi), 0);                      // [edi]: the vtable pointer, loaded before the 0x00424310 call
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, engine, U(self));
    h2::vcallOn<uint32_t>(&vtOwner, 24, P(edi), U(h2::gaddr(0x0068AD68)), ref, 0x10u);
    return U(self);
}

} // namespace h2::impl
