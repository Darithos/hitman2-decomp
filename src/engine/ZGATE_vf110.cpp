// ZGATE vtable slot 110 -- 0x0043A7D0 -- load the gate's properties from a ZPropertyList stream (4 flag bytes, a 12-element float block, one more byte), then flag-update the sub-object at +8.
//
//   uint32_t __thiscall ZGATE_vf110(ZGATE* this, ZPropertyStream* stream);      // RET 4; EAX = the result of the LAST call (0x005BBFA0)
//
// Frame of the original: `sub esp,8` = one 8-byte local (locA), plus the stream ARGUMENT slot [esp+0x14], which the original reuses as a 4-byte scratch dword (slot): it is
// initialised with the stream pointer itself and is only overwritten when the reader writes it, so `slot != 0` can be true even if the reader wrote nothing.
//
//   callThis(0x0047E340, this, stream)                  // `ret 4` stub (GetDefaultDLCFiles), __thiscall, 1 stack arg; result ignored
//   this[0x52] = 0
//   callThis(0x005C0070, stream, &locA, 1)              // read 1 element of 8 bytes (double); __thiscall, RET 8; &locA = the 8-byte local, result not used afterwards
//   callThis(0x005C0460, stream, &slot, 1)              // read 1 dword into slot (__thiscall, RET 8)
//   this[0x58] = (slot != 0)                            // `test eax,eax; setnz dl`: the whole dword is tested
//   callThis(0x005C0460, stream, &slot, 1);  this[0x57] = (slot != 0)
//   callThis(0x005C0460, stream, &slot, 1);  this[0x52] = (slot != 0)
//   callThis(0x005C0150, stream, this + 0x19, 12)       // read 12 floats into this+0x19 (__thiscall, RET 8)
//   callThis(0x005C0240, stream, this + 0x53, 1)        // thunk (`jmp 0x005C0460`), __thiscall, RET 8: read 1 dword into this+0x53
//   callThis(0x005BF900, stream)                        // skip-to-end helper, __thiscall, no stack args (a known partial-EAX callee, result ignored)
//   sub = dword [this+8];  this[0x4D] = 0x41200000 (10.0f, unaligned dword store);  the pointer at +8 is read AFTER the previous call, BEFORE the store
//   return callThis(0x005BBFA0, sub, 0, 0x13)           // __thiscall, RET 8; two stack dwords pushed 0x13 first, then 0 (C order: 0, 0x13)
//
// Callee EAX audit: the EAX of the original is the result of 0x005BBFA0 only; every path of it passes `mov eax,edi` (0x005BBFFB) before its RET 8 and nothing before reads EAX,
// so the caller's EAX never leaks into the result (no entryEax / preload thunk). The other callees' results are overwritten before the RET (0x0047E340 is a bare `ret 4`,
// 0x005BF900 writes only AL on some paths, but both are dead).
// Verified in the function lab (tests/lab/ZGATE_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf110(void* self, void* /*edx*/, void* stream) {
    alignas(8) uint8_t locA[8];                                                    // the original's 8-byte local (`sub esp,8`): the 0x005C0070 callee writes one 8-byte element
    uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));    // the original's reused argument slot: starts out holding the stream pointer
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    wr<uint8_t>(self, 0x52, 0u);
    h2::callThis<uint32_t>(0x005C0070, stream, static_cast<void*>(locA), 1u);
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&slot), 1u);
    wr<uint8_t>(self, 0x58, static_cast<uint8_t>(slot != 0u));
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&slot), 1u);
    wr<uint8_t>(self, 0x57, static_cast<uint8_t>(slot != 0u));
    h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&slot), 1u);
    wr<uint8_t>(self, 0x52, static_cast<uint8_t>(slot != 0u));
    h2::callThis<uint32_t>(0x005C0150, stream, static_cast<void*>(me + 0x19), 0xCu);
    h2::callThis<uint32_t>(0x005C0240, stream, static_cast<void*>(me + 0x53), 1u);
    h2::callThis<uint32_t>(0x005BF900, stream);
    void* const sub = rdp(self, 8);
    wr<uint32_t>(self, 0x4D, 0x41200000u);
    return h2::callThis<uint32_t>(0x005BBFA0, sub, 0u, 0x13u);
}

} // namespace h2::impl
