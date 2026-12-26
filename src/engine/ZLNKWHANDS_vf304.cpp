// ZLNKWHANDS vtable slot 304 -- 0x00483E50 -- set hands state 0xE (when `a` is this.vf309()) or 0xF (when `a` is this.vf308()) unless vf239 already reports it.
//
//   uint32_t __thiscall ZLNKWHANDS_vf304(ZLNKWHANDS* this, uint32_t a);          // RET 4; EAX = see below
//
// r = this.vf309();                                                              // vtable +0x4D4, no stack args
// vt = *(uint32_t*)this;                                                         // `mov edx,[esi]` AFTER the call: used for BOTH the vf239 and the vf308 call below
// if (a == r) { s = vt[239](this, 0xE);  if (s & 0xFF) return s;  code = 0xE; }  // +0x3BC, 1 stack arg; EAX at the call = r
// else {
//     r2 = vt[308](this);  if (a != r2) return r2;                               // +0x4D0; EAX = its result
//     vt0 = *(uint32_t*)this;  s = vt0[239](this, 0xF);  if (s & 0xFF) return s;  code = 0xF;      // `mov eax,[esi]`: EAX at the call = the vtable pointer
// }
// vt1 = *(uint32_t*)this;                                                        // `mov ebx,[esi]`: read after the global / engine loads
// h = 0x00424310([0x006A8C64]->0x98 /*ECX*/, a);                                 // GeomPtrToRef, __thiscall, 1 stack arg
// return vt1[271](this, code, h);                                                // vtable +0x43C, 2 stack args; EAX = its result
// EAX AT THE vf239 CALLS: 0x004709E0 (the slot-239 target) writes only AL on its early exits and the result is returned when AL != 0, so both calls go through a naked thunk that preloads ECX and EAX
// like the original (first call: EAX = the vf309 result, second: the vtable pointer). The other results are plain (audit: no leaky target).
// Global read: 0x006A8C64 (pointer, read once per executed path; the engine object at +0x98 is only passed on). Verified in tests/lab/ZLNKWHANDS_vf304.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf304_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uintptr_t vtSlot(uint32_t vt, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u)); }
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf304(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t r = h2::vcall<uint32_t>(self, 309);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                   // mov edx,[esi]
    uint32_t code;
    if (a == r) {
        const uint32_t s = ZLNKWHANDS_vf304_CallEax1(vtSlot(vt, 239), bits(self), r, 0xEu);
        if ((s & 0xFFu) != 0u) return s;
        code = 0xEu;
    } else {
        typedef uint32_t(__thiscall * Fn0)(void*);
        const uint32_t r2 = reinterpret_cast<Fn0>(vtSlot(vt, 308))(self);
        if (a != r2) return r2;
        const uint32_t vt0 = h2::rd<uint32_t>(self, 0);                              // mov eax,[esi]
        const uint32_t s = ZLNKWHANDS_vf304_CallEax1(vtSlot(vt0, 239), bits(self), vt0, 0xFu);
        if ((s & 0xFFu) != 0u) return s;
        code = 0xFu;
    }
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0);                                  // mov ebx,[esi]
    const uint32_t h = h2::callThis<uint32_t>(0x00424310, eng, a);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    return reinterpret_cast<Fn>(vtSlot(vt1, 271))(self, code, h);
}

} // namespace h2::impl
