// ZScrollbar::vf204 -- 0x004C0040 -- when a1 equals the dword at +0xB0: call the window root's vf187 and vf205 (an 8-byte record {0, this} passed by value), and when a2 == 2 also set the
// byte at +0xC8 and call the root's vf204 (the record plus 0, 1); returns 1 in AL (a1 with AL cleared when a1 differs).
//
//   uint32_t __thiscall ZScrollbar_vf204(ZScrollbar* this, uint32_t a1, uint32_t a2);        // RET 8; EAX: see below (AL = 1 / 0 plus junk in bits 8..31, callers read it)
//
//   if (a1 != this[0xB0]) return a1 & 0xFFFFFF00;                                  // `mov eax,[esp+4]` ... `xor al,al` : EAX = a1 with AL cleared
//   A = this.vf170();  A.vf187(this + 0xB4);                                       // slot 0x2A8/4 = 170 (ZWINGROUP_vf170 = 0x004B9180, writes all of EAX: the window root); slot 0x2EC/4 = 187 (result ignored)
//   B = this.vf170();                                                              // again (re-read from the vtable)
//   st = { 0, this }  (an 8-byte record built on the stack: `push esi ; push ecx ; mov ecx,esp ; push 0 ; call 0x004BE970` -> st[0] = 0, EAX = &st)
//   r205 = B.vf205(2, st[0], st[1])                                                // slot 0x334/4 = 205, three dwords, called with EAX = &st (the 0x004BE970 result)
//   if (a2 == 2) {                                                                 // `cmp dword ptr [esp+0x14],2`
//       this[0xC8] = 1;                                                            // byte store
//       C = this.vf170();  st2 = { 0, this };  0x004BE970(&st2, 0)
//       r204 = C.vf204(2, st2[0], st2[1], 0, 1)                                    // slot 0x330/4 = 204, five dwords, called with EAX = &st2
//       return (r204 & 0xFFFFFF00) | 1;                                            // `mov al,1` : only AL is written
//   }
//   this[0xC8] = 0;  return (r205 & 0xFFFFFF00) | 1;                              // `mov al,1`
//
// 0x004BE970 is `mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx ; ret 4`: __thiscall, one stack arg, stores it at [ecx] and returns ecx.
// EAX AT THE RET: AL = 1 and bits 8..31 come from the EAX the original has after the last virtual call (r205 / r204): a real callee may return without writing EAX (then the value is its ENTRY
// EAX = &st / &st2, an address inside the caller's frame), so both calls go through naked thunks that load ECX and EAX like the original (ZScrollbar_vf204_CallEax3 / _CallEax5, eax = the
// 0x004BE970 result). The slot-187 call's result is ignored (EAX is overwritten by the next call); the slot-170 results are used as object pointers only (that callee always writes EAX).
// Verified in the function lab (tests/lab/ZScrollbar_vf204.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx, obj ; mov edx, [obj] ; mov eax, eaxIn ; push a3, a2, a1 ; call [edx + slot*4]    (THREE stack arguments, a1 = first C argument; EAX preloaded)
__declspec(naked) uint32_t __stdcall ZScrollbar_vf204_CallEax3(void* obj, uint32_t slot, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        mov  edx, [eax + edx * 4]
        push dword ptr [esp + 24]       // a3  (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        mov  eax, [esp + 24]            // eaxIn
        call edx
        ret  24
    }
}
// same with FIVE stack arguments
__declspec(naked) uint32_t __stdcall ZScrollbar_vf204_CallEax5(void* obj, uint32_t slot, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        mov  edx, [eax + edx * 4]
        push dword ptr [esp + 32]       // a5
        push dword ptr [esp + 32]       // a4
        push dword ptr [esp + 32]       // a3
        push dword ptr [esp + 32]       // a2
        push dword ptr [esp + 32]       // a1
        mov  eax, [esp + 32]            // eaxIn
        call edx
        ret  32
    }
}
} // namespace

uint32_t __fastcall ZScrollbar_vf204(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (a1 != rd<uint32_t>(self, 0xB0)) return a1 & 0xFFFFFF00u;
    void* const a = h2::vcall<void*>(self, 170);
    h2::vcall<uint32_t>(a, 187, static_cast<const void*>(static_cast<const uint8_t*>(self) + 0xB4));
    void* const b = h2::vcall<void*>(self, 170);
    uint32_t st[2];
    st[1] = u32(self);
    const uint32_t rSt = h2::callThis<uint32_t>(0x004BE970, st, 0u);                     // st[0] = 0 ; returns &st
    const uint32_t r205 = ZScrollbar_vf204_CallEax3(b, 205, rSt, 2u, st[0], st[1]);
    if (a2 == 2) {
        wr<uint8_t>(self, 0xC8, 1);
        void* const c = h2::vcall<void*>(self, 170);
        uint32_t st2[2];
        st2[1] = u32(self);
        const uint32_t rSt2 = h2::callThis<uint32_t>(0x004BE970, st2, 0u);
        const uint32_t r204 = ZScrollbar_vf204_CallEax5(c, 204, rSt2, 2u, st2[0], st2[1], 0u, 1u);
        return (r204 & 0xFFFFFF00u) | 1u;
    }
    wr<uint8_t>(self, 0xC8, 0);
    return (r205 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
