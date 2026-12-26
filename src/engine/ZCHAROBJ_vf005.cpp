// ZCHAROBJ vtable slot 5 -- 0x004BAE70 -- save this object into a save-game stream: the base part (0x004B98F0), then GeomPtrToRef(this->0x120), this->0x98, this->0x124, this->0x18 and a string.
//
//   uint32_t __thiscall ZCHAROBJ_vf005(ZCHAROBJ* this, void* stream);    // RET 4; EAX: see below
//
// if (!(AL = 0x004B98F0(this, stream))) return <that EAX>;               // __thiscall, 1 stack arg (RET 4); the base save, AL = 0/1 (the real one always ends in `mov al,1`)
// ref = 0x00424310(g_pSysInterface->0x98 /*ECX*/, this->0x120);          // GeomPtrToRef, __thiscall, 1 stack arg; g_pSysInterface is a global POINTER (read unchecked); EBX keeps the result
// 0x0042BDC0(stream, this->0x98);  0x0042BDC0(stream, ref);  0x0042BDC0(stream, this->0x124);  0x0042BDC0(stream, this->0x18);     // operator<<(int), __thiscall, RET 4
// s = this->0x9C;  0x0042BF00(stream, s ? s : (char*)0x006A537C);        // operator<<(char*), __thiscall, RET 4; the default string lives at the global address 0x006A537C
// return `mov al,1`;                                                     // PARTIAL EAX write, see below
//
// EAX AT THE RET: early exit = the full EAX of 0x004B98F0. Normal exit: AL = 1, bits 8..31 = those of the result of the LAST call 0x0042BF00 (the stream's own `this`: it ends
// in `mov eax,esi`, i.e. the full EAX is written on every path, so no entry-EAX leak): (r & 0xFFFFFF00) | 1. 0x00424310 -> 0x004283E0 writes the full EAX on all paths and
// 0x004B98F0 writes EAX before it can return (first instruction `mov esi,[esp+8]`, then calls), so plain calls are exact.
// Global read: 0x006A8C64 (pointer); 0x006A537C is passed by ADDRESS (h2::gaddr). Verified in the function lab (tests/lab/ZCHAROBJ_vf005.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCHAROBJ_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = h2::callThis<uint32_t>(0x004B98F0, self, stream);
    if ((base & 0xFFu) == 0u) return base;
    const uint32_t refIn = h2::rd<uint32_t>(self, 0x120);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, refIn);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x98));
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x124));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x18));
    const uint32_t s = h2::rd<uint32_t>(self, 0x9C);
    uint32_t r;
    if (s != 0u) r = h2::callThis<uint32_t>(0x0042BF00, stream, s);
    else r = h2::callThis<uint32_t>(0x0042BF00, stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006A537C))));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
