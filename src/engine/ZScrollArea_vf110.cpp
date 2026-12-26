// ZScrollArea::vf110 (load from a property stream) -- 0x004C2040 -- read the ZCONTROL base properties, two ints (stored as floats at +0xB0 / +0xB4) and an object handle (resolved, stored at +0xA4).
//
//   uint32_t __thiscall ZScrollArea_vf110(ZScrollArea* this, void* stream);          // RET 4; EAX = the result of the LAST call (0x005BF900), see below
//
// 0x004BEFD0(this, stream)                     (__thiscall, RET 4: the ZCONTROL base read; result ignored)
// v = (int)stream;  0x005C0460(stream, &v, 1);  this[0xB0] = (float)v;      (reader = __thiscall on the stream, RET 8, writes one dword per int. `v` is the function's own ARGUMENT SLOT: the
//                                                                            original passes the address of its incoming stack argument, so if the reader writes nothing, v still
//                                                                            holds the stream pointer; FILD dword + FSTP float, stored BEFORE the next read)
// 0x005C0460(stream, &v, 1);  this[0xB4] = (float)v;                         (same slot again)
// h = (uint32_t)this;  0x005C0240(stream, &h, 1)      (h is the 4-byte local reserved by the original's `push ecx` at entry, i.e. it holds `this` until the reader overwrites it)
// obj = 0x0040D7D0(ecx = h)                    (__thiscall, no stack args, plain RET: handle -> object pointer, or 0)
// this[0xA4] = obj;  return 0x005BF900(stream)
//
// EAX AT THE RET: the result of 0x005BF900 (__thiscall, no stack args, skips one record). That callee often returns WITHOUT writing the upper 24 bits of EAX (record type 0xFF: `mov al,[edx]` is
// its only write; other types leave AL = record type and EAX bits 8..31 untouched), i.e. it hands back the EAX it was called with, which in the original is `obj` (the 0x0040D7D0 result:
// `mov [esi+0xa4],eax ; mov ecx,edi ; call 0x5bf900` keeps it in EAX). A plain C++ call cannot choose EAX, so the call goes through a naked thunk (ZScrollArea_vf110_CallEax0) that loads ECX and
// EAX first, as in src/weapons/ZItemAmmo_vf110.cpp.
// Verified in the function lab (tests/lab/ZScrollArea_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZScrollArea_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t h = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));         // the `push ecx` local: ECX = this at entry
    int32_t v = static_cast<int32_t>(reinterpret_cast<uintptr_t>(stream));         // the argument slot the original hands to the reader
    h2::callThis<uint32_t>(0x004BEFD0, self, stream);
    h2::callThis<uint32_t>(0x005C0460, stream, &v, 1u);
    wr<float>(self, 0xB0, static_cast<float>(v));
    h2::callThis<uint32_t>(0x005C0460, stream, &v, 1u);
    wr<float>(self, 0xB4, static_cast<float>(v));
    h2::callThis<uint32_t>(0x005C0240, stream, &h, 1u);
    const uint32_t obj = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(h)));
    wr<uint32_t>(self, 0xA4, obj);
    return ZScrollArea_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)), obj);
}

} // namespace h2::impl
