// FUN_00425d60 -- 0x00425D60 -- eventlist.cpp: save the event list into a chunked stream (header chunks 0xE / 0xD / 9 / 7 / 8, then two "event done" bit sets).
//
//   uint32_t __thiscall FUN_00425d60(void* this, void* s);      // RET 4; EAX = the EAX the last free (0x004029D0) leaves (see below)
//
//   s->vf2(0xE); this->0x00428DA0(s); s->vf2(0xD); s->vf4(&[[0x006A8C64]+0x98]+0xC, 4); this->0x00425F90(s) (ignores ECX);
//   s->vf2(9); s->vf4(&0xC, 4); s->vf4(&0x1000, 4); s->vf2(7);
//   s->vf4(this+0x20, 4); s->vf4(this+0x28, 4); s->vf4(this+0x24, 4); s->vf4(this+0x50, 1); s->vf4(this+0x61, 4);
//   n = this[0x14]->0x005AE000() /*count*/; s->vf4(&n, 4); s->vf2(8); m = this[0x18]->0x005AE000(); s->vf4(&m, 4);
//   bytes = (n / 112 + 7) >> 3;  w = {s, b2 = alloc(bytes), b1 = alloc(bytes), bytes};   (0x004DFA10, cdecl; b1 is allocated first)
//   memset(b1, 0xFF, bytes); memset(b2, 0, bytes); if (n / 112 & 7) b1[bytes-1] = (1 << (n / 112 & 7)) - 1;
//   this->0x004261F0(b1); this->0x00426300(&w);
//   memset(w.b1, 0xFF, w.bytes); if (n / 112 & 7) w.b1[w.bytes-1] = (1 << ...) - 1;      // w.b1 / w.bytes are RE-READ from the struct after the call
//   this->0x004267B0(&w); this->0x00426040(s); free(w.b1); return free(w.b2);           // 0x004029D0 (cdecl), the struct fields re-read
//
// The stream's slots 2 (one argument) and 4 (pointer, size) are virtual calls on the argument (receiver unknown slot 2 / slot 4: a stream class, pops 4 / 8 from the pushes;
// every call balances its own pushes, nothing is left for a later call). The struct w is the original's frame room from esp+0x18 to its end (0x1C bytes, R2); the original keeps
// n in its own argument slot (writes own arg slot; callee-pop RET 4, unobservable: here it is a local).
// EAX: 0x004029D0 hands its argument to the allocator's virtual slot 3 ([[0x006A8C58]]+0xC, any class) or tail-jumps to the CRT free; a slot that does not write EAX returns the
// EAX the free was entered with, which in the original is the previous call's result. Both frees therefore go through a naked preload thunk (callee-EAX rule): the first is entered
// with 0x00426040's EAX, the second with the first free's EAX.
// Verified in tests/lab/FUN_00425d60.cpp.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov eax, eaxIn ; push arg ; call fn ; add esp, 4   -- a __cdecl callee with one argument entered with a chosen EAX.
__declspec(naked) uint32_t __cdecl FUN_00425d60_CallCdecl1Eax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call dword ptr [esp + 8]
        add  esp, 4
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_00425d60(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    h2::vcall<uint32_t>(s, 2, 0xEu);
    h2::callThis<uint32_t>(0x00428DA0, self, s);
    h2::vcall<uint32_t>(s, 2, 0xDu);
    uint8_t* const eng = static_cast<uint8_t*>(h2::rdp(h2::gp(0x006A8C64), 0x98));
    h2::vcall<uint32_t>(s, 4, eng + 0xC, 4u);
    h2::callThis<uint32_t>(0x00425F90, self, s);
    h2::vcall<uint32_t>(s, 2, 9u);
    uint32_t hdr[2] = {0xCu, 0x1000u};
    h2::vcall<uint32_t>(s, 4, &hdr[0], 4u);
    h2::vcall<uint32_t>(s, 4, &hdr[1], 4u);
    h2::vcall<uint32_t>(s, 2, 7u);
    h2::vcall<uint32_t>(s, 4, t + 0x20, 4u);
    h2::vcall<uint32_t>(s, 4, t + 0x28, 4u);
    h2::vcall<uint32_t>(s, 4, t + 0x24, 4u);
    h2::vcall<uint32_t>(s, 4, t + 0x50, 1u);
    h2::vcall<uint32_t>(s, 4, t + 0x61, 4u);
    uint32_t n = h2::callThis<uint32_t>(0x005AE000, h2::rdp(self, 0x14));
    h2::vcall<uint32_t>(s, 4, &n, 4u);
    h2::vcall<uint32_t>(s, 2, 8u);
    uint32_t m = h2::callThis<uint32_t>(0x005AE000, h2::rdp(self, 0x18));
    h2::vcall<uint32_t>(s, 4, &m, 4u);

    const uint32_t groups = n / 112u;                 // the original's 0x24924925 multiply: n / 7 / 16
    const uint32_t bytes = (groups + 7u) >> 3;
    const uint8_t rest = static_cast<uint8_t>(groups & 7u);
    // w: the original's frame from esp+0x18 to its end: {s, b2, b1, bytes, 3 more dwords of room}
    uint32_t w[7] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)), 0u, 0u, bytes, 0u, 0u, 0u};
    w[2] = h2::callCdecl<uint32_t>(0x004DFA10, bytes);
    w[1] = h2::callCdecl<uint32_t>(0x004DFA10, bytes);
    memset(reinterpret_cast<void*>(static_cast<uintptr_t>(w[2])), 0xFF, bytes);
    memset(reinterpret_cast<void*>(static_cast<uintptr_t>(w[1])), 0, bytes);
    if (rest) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(w[2]))[bytes - 1] = static_cast<uint8_t>((1u << rest) - 1u);
    h2::callThis<uint32_t>(0x004261F0, self, w[2]);
    h2::callThis<uint32_t>(0x00426300, self, &w[0]);
    memset(reinterpret_cast<void*>(static_cast<uintptr_t>(w[2])), 0xFF, w[3]);
    if (rest) reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(w[2]))[w[3] - 1] = static_cast<uint8_t>((1u << rest) - 1u);
    h2::callThis<uint32_t>(0x004267B0, self, &w[0]);
    const uint32_t r = h2::callThis<uint32_t>(0x00426040, self, s);
    const uint32_t f1 = FUN_00425d60_CallCdecl1Eax(h2::resolveCall(0x004029D0), r, w[2]);
    return FUN_00425d60_CallCdecl1Eax(h2::resolveCall(0x004029D0), f1, w[1]);
}

} // namespace h2::impl
