// ZSIGTE_SetPointer -- 0x004A26B0 -- (sigtecon.cpp; called by Init at 004A2498 and FrameUpdate at 004A28D5) change the geom id the ZSIGTE points at (this+0xE5): release the old geom
// (slot 48 with 1), store the new id, and initialise the new geom (slot 48 with 0, then 0x004A2660).
//
//   uint32_t __thiscall ZSIGTE_SetPointer(void* this, uint32_t newId);   // RET 4; EAX = see below
//
//   old = [this+0xE5];  if (old == newId) return old;                       // EAX = old (= newId)
//   eax = old;
//   if (old != 0) { o = 0x00424330([[0x006A8C64]+0x98], old);  eax = o;      // __thiscall, one stack arg, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX)
//                   if (o != 0) eax = o->vf48(1); }                          // call [edx+0xC0] (0xC0/4 = 48), ONE stack arg; EAX = o at the call; its result is the exit EAX when newId == 0
//   [this+0xE5] = newId;  if (newId == 0) return eax;
//   n = 0x00424330([[0x006A8C64]+0x98], newId);  if (n == 0) return 0;      // the global is RE-READ
//   n->vf48(0);                                                              // result ignored (0x004A2660 follows); EAX = n at the call (same thunk)
//   return 0x004A2660(this, n);                                              // __thiscall-style, ONE stack arg (the geom), RET 4, does not read ECX; its EAX is whatever its two virtual calls leave
//
// EAX AT THE RET: old, 0, the vf48 result of the RELEASE call (receiver class unknown, so a naked preload thunk with EAX = o as in the original) or the full result of 0x004A2660 (its
// first instruction writes EAX, so no preload for that call). Slot 48: `receiver unknown slot 48`; the code is esp-relative and its epilogue pops, so it only works when the call pops its
// one argument; rule (m) not applied. Global: g_pSysInterface 0x006A8C64 (pointer, read once per lookup).
// Verified in the function lab (tests/lab/ZSIGTE_SetPointer.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,o ; mov eax,ecx ; mov edx,[ecx] ; push arg ; call [edx+0xC0]    (EAX = o at the call)
__declspec(naked) uint32_t __stdcall ZSIGTE_SP_Call48(void* /*o*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0xC0]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZSIGTE_SetPointer(void* self, void* /*edx*/, uint32_t newId) {
    const uint32_t old = h2::rd<uint32_t>(self, 0xE5);
    if (newId == old) return old;
    uint32_t eax = old;
    if (old != 0u) {
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        void* const o = h2::callThis<void*>(0x00424330, eng, old);
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(o));
        if (o != nullptr) eax = ZSIGTE_SP_Call48(o, 1u);
    }
    h2::wr<uint32_t>(self, 0xE5, newId);
    if (newId == 0u) return eax;
    void* const sys2 = h2::gp(0x006A8C64);
    void* const eng2 = h2::rdp(sys2, 0x98);
    void* const n = h2::callThis<void*>(0x00424330, eng2, newId);
    if (n == nullptr) return 0u;
    ZSIGTE_SP_Call48(n, 0u);                                   // result ignored; EAX = n at the call as in the original (`mov esi,eax ... call [edx+0xC0]`)
    return h2::callThis<uint32_t>(0x004A2660, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n)));
}

} // namespace h2::impl
