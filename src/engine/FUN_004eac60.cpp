// FUN_004eac60 -- 0x004EAC60 -- (hm2basecamera.cpp) the base-camera Load(stream): reset the camera (0x004EADE0), load the base object part (0x004C4D60), look a resource
// id up by the name constant at 0x00684EB4 and store its handle at this+0x8E, then read the camera fields from the stream.
//
//   uint32_t __thiscall FUN_004eac60(void* this, void* stream);    // RET 4
//
//   0x004EADE0(this)                                     __thiscall, no stack argument (RET 0)
//   0x004C4D60(this, stream)                             __thiscall, RET 4
//   o = 0x00422270([g_pSysInterface+0x98])               __thiscall, RET 0 (`lea eax,[ecx+0x1C4B]`)
//   id = 0; o->slot34(0x00684EB4, &id)                   virtual +0x88 of that object, two arguments (the original uses its own stream argument slot as `id`; here a local)
//   [this+0x8E] = 0x00424330([g_pSysInterface+0x98], id) thunk, __thiscall, one argument (the global is re-read)
//   then the stream reads: helpers 0x0042BDE0 (dword) / 0x0042BEA0 (12 bytes) / 0x0042BEE0 (36 bytes) (__thiscall on the stream, one pointer, RET 4), and the stream's
//   own virtual slot 6 (+0x18, read(dst, size), two arguments: the helpers themselves call it with two pushes and RET 4 = they balance only if it pops 8).
//
// EAX AT THE RET: `mov al,1` after the last stream slot-6 call: (EAX that call returns & 0xFFFFFF00) | 1. The receiver is the stream (any class), so per the callee-EAX rule
// the last call goes through the naked thunk FUN_004eac60_Read6Eax that enters it with the original's EAX: the result of the previous slot-6 call (the
// `lea eax,[edi+0x149]` before that call is overwritten by its result). That previous call can itself leave EAX untouched and hand back ITS entry EAX (this+0x149, from
// `lea eax,[edi+0x149]`), so it goes through the same thunk with that preload. The test's slot-6 mock passes its entry EAX through on any call.
// Verified in the function lab (tests/lab/FUN_004eac60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __thiscall stream->slot6(dst, n) entered with EAX = eaxIn: ECX = stream, EDX = eaxIn, stack = dst, n; the callee pops the 8 bytes (as __fastcall with 2 stack args expects).
__declspec(naked) uint32_t __fastcall FUN_004eac60_Read6Eax(void* /*stream*/, uint32_t /*eaxIn*/, void* /*dst*/, uint32_t /*n*/) {
    __asm {
        mov  eax, edx
        mov  edx, dword ptr [ecx]
        jmp  dword ptr [edx + 18h]
    }
}
} // namespace

uint32_t __fastcall FUN_004eac60(void* self, void* /*edx*/, void* stream) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x004EADE0, self);
    h2::callThis<uint32_t>(0x004C4D60, self, stream);
    void* const o = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t id = 0;
    h2::vcall<uint32_t>(o, 34, h2::gaddr(0x00684EB4), &id);
    h2::wr<uint32_t>(self, 0x8E, h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), id));
    auto dw = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BDE0, stream, s + off); };
    auto m12 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BEA0, stream, s + off); };
    auto m36 = [&](uint32_t off) { h2::callThis<uint32_t>(0x0042BEE0, stream, s + off); };
    auto rd6 = [&](uint32_t off, uint32_t n) { h2::vcall<uint32_t>(stream, 6, s + off, n); };
    dw(0x8A);
    rd6(0x92, 0x10);
    rd6(0x9A, 0x10);
    m12(0xA2);
    m12(0xAE);
    m36(0xBA);
    m12(0xDE);
    m36(0xEA);
    rd6(0x10E, 0xC);
    rd6(0x11A, 0xC);
    rd6(0x128, 4);
    rd6(0x12C, 4);
    dw(0x130);
    dw(0x134);
    rd6(0x138, 1);
    rd6(0x139, 0x10);
    const uint32_t prev = FUN_004eac60_Read6Eax(stream, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s + 0x149)), s + 0x149, 0xC);
    const uint32_t r = FUN_004eac60_Read6Eax(stream, prev, s + 0x155, 0xC);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
