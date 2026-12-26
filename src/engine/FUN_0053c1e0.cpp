// FUN_0053c1e0 -- 0x0053C1E0 -- guimain.cpp: saves a GUI window's state into a save-game stream (`s`, the stack argument): clears flag bit 6 of this[8], then
// writes the window's fields with the stream's writers, and finally lets the embedded object at this+0xCDA save itself (its vtable slot 0).
//
//   uint32_t __thiscall FUN_0053c1e0(void* this, void* s);   // RET 4. No direct caller resolved here.
//
//   this[8] &= ~0x40;                     (the value of this[0x72] is read before the store, as in the original)
//   0x0042BDC0(s, this[0x72]);            (thiscall RET 4: write a dword; all writers below are thiscall RET 4 on `s`)
//   0x0042BFF0(s, this + 0x7A);
//   0x0042BDC0(s, this[off]) for off = 0x12A 0x12E 0x132 0x136 0x158 0x15C 0x160 0x164 0x168, 0xBF0 .. 0xC14 (step 4), 0xC2C 0xCD2 0xCD6;
//   s->vf4(this + 0xD69, 3);              (+0x10: write 3 bytes; two stack arguments)
//   0x0042BDC0(s, this[0xD6C]);  0x0042BF00(s, this + 0xD70);  0x0042C0B0(s, this[0x154]);
//   for (k = 0; k < 4; ++k) 0x0042BDC0(s, this[0xDB0 + 4 * k]);
//   (this + 0xCDA)->vf0(s);               (`mov eax,[esi+0xCDA] ; lea ecx,[esi+0xCDA] ; push edi ; call [eax]`)
//   return AL = 1;
//
// EAX AT THE RET: `mov al,1` after the slot-0 call, so bits 8..31 are that virtual call's EAX. Callee-EAX rule: the call goes through a naked preload thunk
// (FUN_0053c1e0_CallEax1) that enters the callee with EAX = the vtable pointer read from this+0xCDA, as the original has it (`mov eax,[esi+0xCDA]`).
// Verified in the function lab (tests/lab/FUN_0053c1e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __stdcall(fn, ecx, eax, a1): mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn  -- a __thiscall callee with one stack argument that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_0053c1e0_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0053c1e0(void* self, void* /*edx*/, void* s) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(t, 8) & ~0x40u;
    const uint32_t v72 = h2::rd<uint32_t>(t, 0x72);
    h2::wr<uint32_t>(t, 8, flags);
    h2::callThis<uint32_t>(0x0042BDC0, s, v72);
    h2::callThis<uint32_t>(0x0042BFF0, s, t + 0x7A);
    static const uint16_t kDwords[] = {0x12A, 0x12E, 0x132, 0x136, 0x158, 0x15C, 0x160, 0x164, 0x168, 0xBF0, 0xBF4, 0xBF8, 0xBFC,
                                       0xC00, 0xC04, 0xC08, 0xC0C, 0xC10, 0xC14, 0xC2C, 0xCD2, 0xCD6};
    for (uint16_t off : kDwords) h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, off));
    h2::vcall<uint32_t>(s, 4, t + 0xD69, 3u);
    h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0xD6C));
    h2::callThis<uint32_t>(0x0042BF00, s, t + 0xD70);
    h2::callThis<uint32_t>(0x0042C0B0, s, h2::rd<uint32_t>(t, 0x154));
    for (uint32_t k = 0; k < 4; ++k) h2::callThis<uint32_t>(0x0042BDC0, s, h2::rd<uint32_t>(t, 0xDB0 + 4 * k));
    const uint32_t vt = h2::rd<uint32_t>(t, 0xCDA);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0);
    const uint32_t r = FUN_0053c1e0_CallEax1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(t + 0xCDA)), vt,
                                             static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s)));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
