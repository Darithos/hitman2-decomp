// FUN_005bb120 -- 0x005BB120 -- store the word handle of the pointer `p` at this+0x5C (m.vf22(p) through the geometry manager; 0 for a null pointer).
//
//   uint32_t __thiscall FUN_005bb120(void* this, void* p);        // RET 4; EAX = 0 when p == 0, else the callee's result (full EAX)
//
//   if (p == 0) { *(uint16_t*)(this + 0x5C) = 0; return 0; }               // `mov word [esi+0x5c],0` ; EAX = p = 0
//   sys = [[0x006643D8]];  edb = [sys + 0x98];  m = [edb + 4];             // 0x006643D8: .rdata cell holding 0x006A8C64; m = the geometry manager (vtable 0x0063F598)
//   r = m.vf22(p);                                                         // `mov edx,[ecx] ; push eax ; call [edx+0x58]`: __thiscall, ONE stack argument, popped by the callee (RET 4)
//   *(uint16_t*)(this + 0x5C) = (uint16_t)r;                               // `mov [esi+0x5c],ax`: only the low word is stored
//   return r;                                                              // EAX = the call's result, untouched
//
// CALLEE-EAX: EAX at the call is p (non-zero here). The slot-22 target of the manager class (vtable 0x0063F598) is 0x00429590 (`mov eax,[esp+4] ; test eax,eax ; je Z ; sub eax,[ecx+0x51] ; sar eax,5 ;
// inc eax ; ret 4`; the null path `xor ax,ax` is the only one that keeps the upper bits, and it is not reachable from here because p != 0). The receiver is a loaded pointer, so the call goes through a naked
// thunk that loads ECX, EAX (= p) and EDX (= the vtable) like the original.
// Callers (FUN_005BA620 0x005BA78F, Hide 0x005BC2F3 ...) push the pointer and call: __thiscall, one stack argument (RET 4).
// Globals: 0x006643D8 is .rdata (constant, read with g<>); g_pSysInterface 0x006A8C64 is read once (pointer fixture in the lab test).
// Verified in the function lab (tests/lab/FUN_005bb120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005bb120_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005bb120(void* self, void* /*edx*/, void* p) {
    if (p == nullptr) {
        h2::wr<uint16_t>(self, 0x5C, 0);
        return 0u;
    }
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    const uint32_t vt = h2::rd<uint32_t>(m, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x58);
    const uint32_t r = FUN_005bb120_CallThis1(fn, P(m), P(p), vt, P(p));
    h2::wr<uint16_t>(self, 0x5C, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
