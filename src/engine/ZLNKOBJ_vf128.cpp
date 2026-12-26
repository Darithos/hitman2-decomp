// ZLNKOBJ vtable slot 128 -- 0x0047E470 -- allocate and zero the link-object's entry table (n entries of 24 bytes) and let the object finish its set-up through two virtual methods.
//
//   uint32_t __thiscall ZLNKOBJ_vf128(ZLNKOBJ* this);        // RET 0 (no arguments); EAX = the result of the last virtual call (slot 154), see below
//
// sys = [0x006A8C64] (g_pSysInterface); X = [sys+0x18A0]; Y = [X+0x18]; a = [[this+8]+0x68]
// n = Y->vf34(a)          // call [[Y]+0x88], 1 stack arg (RET 4);  [this+0x20] = n
// [this+0x6C] = X->vf34(n)   // X re-read from [[0x006A8C64]+0x18A0] (global and field are read AFRESH), call [[X]+0x88], arg = n (the value kept in EAX), result stored
// size = [this+0x20]*24 (re-read; 32-bit wrap)  -> p = 0x004DFA10(size) (cdecl, 1 arg, allocator)   ; [this+0x1C] = p
// zero fill, `rep stosd` (DF clear): ([this+0x20] re-read AGAIN after the allocator)*24 >> 2 dwords from p, then `rep stosb` of (size&3) bytes (always 0: 24*n is a multiple of 4; the
//   instruction still runs with ECX = 0). Done as explicit forward loops through volatile pointers.
// b = 0x00613880(this)    // __stdcall (RET 4), no ECX use; result kept in EBX
// vt = [this] (read ONCE after that call, both slots go through it); r = this->vf170()  (call [vt+0x2A8], no stack args, EAX at the call = b)
// return this->vf154(b, r)  (call [vt+0x268], two stack args pushed r then b, RET 8, EAX at the call = r)
//
// EAX AT THE RET: the result of the slot-154 virtual call, UNTOUCHED. The callee may be any of the receiver-class targets and a target that leaves EAX partly untouched hands back the EAX it was
// called with (= r, the slot-170 result): hence every call whose result matters goes through a naked preload thunk with the EAX the original has at that call
// (arg for the two slot-34 calls, size for the allocator, b for slot 170, r for slot 154). The 0x00613880 result needs none: that callee writes EAX at its very first loads on every path
// (its tail `jmp [edx+0x94]` target is inside the real callee, called for real in both).
// Unchecked by the lab: (a) the real vtable targets (slots 34, 154, 170 and the allocator are mocked); (b) counts so large that the zero fill leaves the allocation (the test keeps n small);
// (c) DF is assumed clear (ABI); (d) EDX/ECX contents at the callees other than ECX = receiver.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// Preload thunks: ECX = ecxv, EAX = eaxIn at the call (callee-EAX rule), callee pops its own stack arguments (thiscall RET n).
__declspec(naked) uint32_t __stdcall Vf128_CallE0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall Vf128_CallE1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall Vf128_CallE2(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// cdecl callee with one stack argument (the caller pops it): EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall Vf128_CallC1(uint32_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        push dword ptr [esp + 12]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
// the method at byte offset `off` of the vtable of `obj`
inline uint32_t slotFn(const void* obj, uintptr_t off) { return rd<uint32_t>(rdp(obj, 0), off); }
} // namespace

uint32_t __fastcall ZLNKOBJ_vf128(void* self, void* /*edx*/) {
    const void* const x0 = rdp(h2::gp(0x006A8C64), 0x18A0);
    const uint32_t a = rd<uint32_t>(rdp(self, 8), 0x68);
    const void* const y = rdp(x0, 0x18);
    const uint32_t n = Vf128_CallE1(slotFn(y, 0x88), A(y), a, a);
    wr<uint32_t>(self, 0x20, n);
    const void* const x = rdp(h2::gp(0x006A8C64), 0x18A0);
    const uint32_t r2 = Vf128_CallE1(slotFn(x, 0x88), A(x), n, n);
    wr<uint32_t>(self, 0x6C, r2);
    const uint32_t cnt = rd<uint32_t>(self, 0x20);
    const uint32_t size = cnt * 24u;                                   // lea eax,[eax+eax*2]; shl eax,3
    const uint32_t p = Vf128_CallC1(h2::resolveCall(0x004DFA10), size, size);
    const uint32_t bytes = rd<uint32_t>(self, 0x20) * 24u;             // [this+0x20] read again after the allocator
    wr<uint32_t>(self, 0x1C, p);
    volatile uint32_t* d4 = reinterpret_cast<volatile uint32_t*>(static_cast<uintptr_t>(p));
    for (uint32_t k = bytes >> 2; k != 0; --k) *d4++ = 0u;             // rep stosd, DF clear
    volatile uint8_t* d1 = reinterpret_cast<volatile uint8_t*>(d4);
    for (uint32_t k = bytes & 3u; k != 0; --k) *d1++ = 0u;             // rep stosb (ECX = 0: 24*n is a multiple of 4)
    const uint32_t b = h2::callStd<uint32_t>(0x00613880, self);
    const void* const vt = rdp(self, 0);                               // mov edi,[esi]: ONE read, both slots go through it (vf170 may change [this])
    const uint32_t r = Vf128_CallE0(rd<uint32_t>(vt, 0x2A8), A(self), b);
    return Vf128_CallE2(rd<uint32_t>(vt, 0x268), A(self), r, b, r);
}

} // namespace h2::impl
