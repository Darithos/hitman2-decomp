// ZLNKWHANDS vtable slot 325 -- 0x004812C0 -- "hand grab / drop": depending on this.vf312() either drive the hand sub-object at this+0x374 / this+0x374, or forward the object `obj`.
// (the same method sits in ZActor, ZLNKWHANDS and ZTRACKLNKHM2)
//
//   uint32_t __thiscall ZLNKWHANDS_vf325(ZLNKWHANDS* this, void* obj, uint32_t flag);     // RET 8; EAX = see below (never void: every path returns a callee's EAX or 0)
//
// r1 = this.vf312();                                   // slot 0x4E0/4 (a thunk: it forwards to the hand sub-object); full 32-bit value, `cmp eax,1` / `test eax,eax`
// if ((uint8_t)flag == 0 && r1 != 0) {                  // `mov cl,[esp+0x18]; test cl,cl` - ONLY the low byte of the pushed dword is tested
//     if (r1 == 1) {
//         sub = this+0x374;  o = sub.vf4();  if (o == 0) return 0;                       // slot 4 = +0x10, no args; EAX = o = 0
//         o.vf171(1, 0);                                                                       // slot 0x2AC/4, TWO stack args (pushed 0, then 1), result ignored
//         0x0046FF80(this+0x378, this, 0, {0, 0, 0, -1} by value);                          // __thiscall, RET 24 = SIX stack dwords: (this, 0, 0, 0, 0, 0xFFFFFFFF)
//         return sub.vf2(this, 0);                                                             // slot 2 = +0x8, TWO args (this, 0); EAX AT THE CALL = [sub] (vtable pointer)
//     } else {
//         sub = this+0x374;  o = sub.vf4();  if (o == 0) return 0;
//         0x0046FF80(this+0x378, this, 0, 0, 0, 0, 0xFFFFFFFF);
//         sub.vf2(this, 0);                                                                    // result ignored
//         o.vf171(0, 0);                                                                       // result ignored
//         return this.vf275(o);                                                                // slot 0x44C/4 (the thunk 0x00481800), ONE arg; EAX AT THE CALL = [this] (vtable pointer)
//     }
// }
// if (obj == 0) return this.vf316(0);                                  // slot 0x4F0/4 (thunk 0x00481160), ONE arg; EAX AT THE CALL = r1 (nothing writes EAX since the first call)
// ref = 0x00424310([[g_pSysInterface]+0x98] /*ECX*/, obj);    // GeomPtrToRef (tail jump to 0x004283E0), one stack arg, full EAX
// this.vf316(ref);                                                 // result ignored
// return obj.vf171(0, 0);                                         // EAX AT THE CALL = [obj] (vtable pointer); `obj` is any class: the result is returned
//
// EAX AT THE RET (callee-EAX rule; each returned call goes through a naked helper that loads ECX, EAX and the stack arguments like the original):
//   * sub.vf2 = 0x004802C0 (RET 8): audit says not leaky; EAX preloaded with the sub-object's vtable pointer anyway.
//   * this.vf275 = the thunk 0x00481800 (`mov eax,[ecx]; jmp [eax+0x4C4]`): overwrites EAX first; preloaded with [this] anyway.
//   * this.vf316 = the thunk 0x00481160 (overwrites EAX first); preloaded with r1 anyway.
//   * obj.vf171: the receiver's class is arbitrary (the argument pointer): preloaded with the vtable pointer, exactly like the original.
// The paths that end in `o == 0` return 0 (`test eax,eax; jz`: EAX is that zero).
// R2 / struct: `sub esp,0x10; mov ebp,esp; ...` builds {0,0,0,-1} in a 16-byte stack area that becomes the LAST FOUR of the six stack dwords of the 0x0046FF80 call (callee pops 24):
// the call is made with six scalar arguments, and the callee only reads them (RET 24 and its `[esp+0x..]` reads confirm six dwords).
//
// NOT CHECKED BY THE LAB (assumptions): (1) EDX/ESI/EDI/EBX/EBP values at the calls are not replicated beyond what the targets read (the original has ESI = this, EDI = obj/sub-result, EBX
// = a sub-object pointer, EBP = the struct address in callee-saved registers, which the callees preserve; the targets 0x004802C0/0x00481140/0x00481160/0x00481800 start with ECX-based code);
// (2) the two sub-objects (this+0x30C / +0x374) are built by 0x0047FF60 with vtable 0x0064ADEC (slot 4 = 0x00480420, slot 2 = 0x004802C0) - a derived class could differ; (3) the
// result of 0x00424310 / 0x0046FF80 is full EAX (0x00424310 = `mov ecx,[ecx+4]; jmp 0x004283E0`); (4) the register EAX in the game's own state at entry never matters (every path overwrites it).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf325.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn           -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf325_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  ecx, [esp + 12]            // ecxv   (the push moved ESP by 4)
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn
        ret  16
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn  -- the same with TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf325_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  ecx, [esp + 16]            // ecxv   (two pushes: ESP moved by 8)
        mov  eax, [esp + 20]            // eaxIn
        call dword ptr [esp + 12]       // fn
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf325(void* self, void* /*edx*/, void* obj, uint32_t flag) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t r1 = h2::vcall<uint32_t>(self, 312);
    if ((flag & 0xFFu) == 0 && r1 != 0) {
        if (r1 == 1) {
            void* const sub = base + 0x374;
            void* const o = h2::vcall<void*>(sub, 4);
            if (o == nullptr) return 0u;
            h2::vcall<uint32_t>(o, 171, 1u, 0u);
            h2::callThis<uint32_t>(0x0046FF80, base + 0x378, u32(self), 0u, 0u, 0u, 0u, 0xFFFFFFFFu);
            const uint32_t vt = rd<uint32_t>(sub, 0);
            return ZLNKWHANDS_vf325_CallEax2(rd<uint32_t>(rdp(sub, 0), 8), u32(sub), vt, u32(self), 0u);
        }
        void* const sub = base + 0x374;
        void* const o = h2::vcall<void*>(sub, 4);
        if (o == nullptr) return 0u;
        h2::callThis<uint32_t>(0x0046FF80, base + 0x378, u32(self), 0u, 0u, 0u, 0u, 0xFFFFFFFFu);
        h2::vcall<uint32_t>(sub, 2, u32(self), 0u);
        h2::vcall<uint32_t>(o, 171, 0u, 0u);
        const uint32_t vt = rd<uint32_t>(self, 0);
        return ZLNKWHANDS_vf325_CallEax1(rd<uint32_t>(rdp(self, 0), 0x44C), u32(self), vt, u32(o));
    }
    if (obj == nullptr) return ZLNKWHANDS_vf325_CallEax1(rd<uint32_t>(rdp(self, 0), 0x4F0), u32(self), r1, 0u);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), u32(obj));
    h2::vcall<uint32_t>(self, 316, ref);
    const uint32_t vt = rd<uint32_t>(obj, 0);
    return ZLNKWHANDS_vf325_CallEax2(rd<uint32_t>(rdp(obj, 0), 0x2AC), u32(obj), vt, 0u, 0u);
}

} // namespace h2::impl
