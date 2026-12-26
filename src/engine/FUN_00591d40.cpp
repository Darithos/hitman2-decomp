// FUN_00591d40 -- 0x00591D40 -- car.cpp: append a pair of dwords (a1, a2) to a ring buffer of 8-byte entries kept in the object (a push_back that wraps the write position).
//
//   uint32_t __thiscall FUN_00591d40(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the entry address written (normal path) or the result of 0x00591DD0 (buffer full)
//
//   count = this[0xC] ; cap = this[8] ;                               // signed compare
//   if (count < cap) {                                                // jge not taken
//       p = this[4] + count*8 ; base = this[0] ; lim = base + cap*8 ;
//       if (!(p < lim /*unsigned*/)) p = base + (((int32_t)(p - base - cap*8)) >> 3) * 8 ;   // sar 3 then *8
//       p[0] = a1 ; p[1] = a2 ; ++this[0xC] ; return p ;
//   }
//   q = this[4] ; q[0] = a1 ; q = this[4] /*re-read*/ ; q[1] = a2 ;   // full: write at the current position, then ask 0x00591DD0 to grow / wrap
//   return 0x00591DD0(this, &this[4]) ;                               // __thiscall, 1 stack argument = this+4, RET 4
//
// Callee-EAX: EAX at the 0x00591DD0 call is `this+4` (`lea eax,[ecx+4]`) and the result reaches EAX, so that call goes through a naked preload thunk (ECX, EAX = this+4, one stack argument);
// the lab mock is a naked pass-through. No globals. Verified in tests/lab/FUN_00591d40.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl sri00591d40_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall sri00591d40_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call sri00591d40_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// lea eax,[ecx+4] ; push eax ; call 0x00591DD0   (ECX = this, EAX = this+4 at the call)
__declspec(naked) uint32_t __stdcall sri00591d40_Call591DD0(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        lea  eax, [ecx + 4]
        push eax
        push 0x00591DD0
        call sri00591d40_ResEdx
        call edx
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00591d40(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const int32_t count = h2::rd<int32_t>(self, 0x0C);
    const int32_t cap = h2::rd<int32_t>(self, 0x08);
    if (count >= cap) {
        void* q = h2::rdp(self, 0x04);
        h2::wr<uint32_t>(q, 0, a1);
        q = h2::rdp(self, 0x04);
        h2::wr<uint32_t>(q, 4, a2);
        return sri00591d40_Call591DD0(self);
    }
    uint32_t p = h2::rd<uint32_t>(self, 0x04) + static_cast<uint32_t>(count) * 8u;
    const uint32_t base = h2::rd<uint32_t>(self, 0x00);
    const uint32_t off = static_cast<uint32_t>(cap) * 8u;
    if (!(p < base + off)) {
        const int32_t d = static_cast<int32_t>(p - base - off) >> 3;
        p = base + static_cast<uint32_t>(d) * 8u;
    }
    h2::wr<uint32_t>(reinterpret_cast<void*>(p), 0, a1);
    h2::wr<uint32_t>(reinterpret_cast<void*>(p), 4, a2);
    h2::wr<uint32_t>(self, 0x0C, h2::rd<uint32_t>(self, 0x0C) + 1u);
    return p;
}

} // namespace h2::impl
