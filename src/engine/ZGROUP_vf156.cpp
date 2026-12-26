// ZGROUP vtable slot 156 -- 0x0043FF30 -- add the child object O to this group: detach it from its old parent, register it, link it into the group's child list (groups at the head, other
// children after the last non-group child or at the tail), bump the child counter, then notify the engine / the group / the geometry object and update O's flags.
//
//   uint32_t __thiscall ZGROUP_vf156(ZGROUP* this, ZGEOM* O, bool a2 /*byte*/, bool a3 /*byte*/);        // RET 12; EAX = the result of the last call 0x005BAA80(O, 0) (see below)
//
// flags(P) = P ? [[P+0xC]+0x23] : 0x200002 (the class flags of a payload P; 0x100000 = group).
//   0x005BDA20(O);                                                   // getter, result dead
//   if (O+0x50) { p = 0x005BDA20(O); p->vf157(O, 0); }               // +0x274, two stack args: detach from the old parent
//   if (([this+8]+0x3C & 0x400) && !(O+0x3C & 0x400)) 0x005BB160(O);
//   if (0x005BF820(ECX = flags(O+0x54), EDX = O+0x3C) == 2) {        // register-argument helper, plain RET, full EAX
//       X = [[g_pSysInterface]+0x98]+4;  this+0x48 = X->vf14(this+0x48, O, O);       // +0x38, three stack args; EAX at the call = X's vtable; result stored (full EAX)
//   }
//   0x005BDA10(O, [this+8]);                                         // RET 4
//   if (a2 && !(flags(O+0x54) & 0x100000)) {                         // insert after the last leading non-group child
//       e = this+0x54; last = 0;
//       if (e) { while (!(flags(e+0x54) & 0x100000)) { last = e; e = 0x005BB070(e); if (!e) break; }  if (last) { ...insert after `last` (see the code) ...; goto done; } }
//       goto tail;
//   }
//   if (flags(O+0x54) & 0x100000) { head: O+0x60 = this+0x50; 0x005BB0A0(O, 0); if (this+0x50) 0x005BB0A0(this+0x50, O); else this+0x54 = O; this+0x50 = O; goto done; }
//   tail: 0x005BB0A0(O, this+0x54); O+0x60 = 0; if (this+0x54) { (this+0x54)+0x60 = O; this+0x54 = O; } else { this+0x50 = O; this+0x54 = O; }
//   done:
//   this+0x4C += 1;
//   if ([this+8]+0x3C & 0x800) 0x005BC210(O, 1);
//   if (byte[[sys]+0x98]+0xBAB] && !(O+0x3C & 0x40000) && a3) 0x00404C80(O);       // a bare RET
//   if (O+0x54 && [[O+0x54]+0xC]+0x23 == 0x20001C) { vt = this->vtable; ref = 0x00424300([[sys]+0x98], O); vt[147](this, ref); }   // vtable read BEFORE the 0x00424300 call
//   if (a = 0x005BDA60([this+8])) a->vf183(O);                        // +0x2DC
//   if (b = 0x005BDAC0([this+8])) b->vf181(O);                        // +0x2D4
//   if ((O+0x3C & 0x40000) || ((flags(O+0x54) & 0x100000) && ([O+0x54]+0x30 & 0x8000))) this->vf154();        // +0x268
//   if ((flags(O+0x54) & 0x800000) || ((flags(O+0x54) & 0x100000) && ([O+0x54]+0x30 & 0x10000))) 0x00440270(this);   // flags read twice
//   f = [this+8]+0x3C;  if (f & 0x40040000) 0x005BB3F0(O, (f & 0x40000) ? [this+8] : 0x005BF250([this+8]));
//   e = O+0x3C;  eax = e;
//   if (!(e & 0x200C00) && (e & 0x40000)) { eax = O+0x64; if (eax == 0) eax = 0x005BE010(O); eax = 0x005BE4D0(O); }
//   return 0x005BAA80(O, 0);
//
// EAX AT THE RET: the result of 0x005BAA80 (RET 4), which returns WITHOUT writing EAX on several paths (e.g. `test edx,0x202C00; jne -> ret 4` at its start), handing back the EAX it was
// called with: [O+0x3C] (`mov eax,[esi+0x3C]`), or [O+0x64], or the EAX left by 0x005BE4D0 (whose own EAX may be that of 0x005BE010 / [O+0x64]). The three calls are made through naked thunks
// that preload EAX with the original's value and return the callee's EAX, so the chain is reproduced whatever those callees do.
// CALLEE-EAX (other calls whose result is used): 0x005BDA20 (full: [O+0x50] or [[O+0x50]+0x54]), 0x005BF820 (full on every path), X->vf14 (receiver loaded from the engine object: any class:
// naked thunk with EAX = X's vtable pointer like the original), 0x005BB070 / 0x005BDA60 / 0x005BDAC0 / 0x005BF250 (full on every path, read with capstone), 0x00424300 -> 0x00428370 (full).
// Globals: 0x006A8C64 (g_pSysInterface, pointer) read three times as in the original (vf14 receiver; the 0xBAB byte; the 0x00424300 engine).
// Unchecked by the lab: the real callees (all mocked), the RET n of the virtual slots (inferred from the pushes: vf157 8, vf14 12, vf147 / vf183 / vf181 4, vf154 0).
// Verified in the function lab (tests/lab/ZGROUP_vf156.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, no stack arguments; may leave EAX untouched)
__declspec(naked) uint32_t __stdcall ZGROUP_vf156_CallEax0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, one stack argument, RET 4)
__declspec(naked) uint32_t __stdcall ZGROUP_vf156_CallEax1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
// push a3, a2, a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   (__thiscall, three stack arguments, RET 12)
__declspec(naked) uint32_t __stdcall ZGROUP_vf156_CallEax3(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call dword ptr [esp + 16]
        ret  24
    }
}
inline const void* P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
inline void* PW(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t flagsOf(uint32_t payload) { return payload != 0u ? h2::rd<uint32_t>(h2::rdp(P(payload), 0xC), 0x23) : 0x200002u; }
typedef uint32_t(__fastcall* RegFn)(uint32_t ecx, uint32_t edx);        // 0x005BF820: ECX / EDX register arguments, plain RET
typedef uint32_t(__thiscall* Th1)(void* self, uint32_t a1);
} // namespace

uint32_t __fastcall ZGROUP_vf156(void* self, void* /*edx*/, void* O, uint32_t a2, uint32_t a3) {
    const uint32_t o = bitsOf(O);
    h2::callThis<uint32_t>(0x005BDA20, O);
    if (h2::rd<uint32_t>(O, 0x50) != 0u) {
        void* const parent = PW(h2::callThis<uint32_t>(0x005BDA20, O));
        h2::vcall<uint32_t>(parent, 157, o, 0u);
    }
    if ((h2::rd<uint32_t>(h2::rdp(self, 8), 0x3C) & 0x400u) != 0u && (h2::rd<uint32_t>(O, 0x3C) & 0x400u) == 0u) h2::callThis<uint32_t>(0x005BB160, O);
    {
        const uint32_t p54 = h2::rd<uint32_t>(O, 0x54);
        const uint32_t f3c = h2::rd<uint32_t>(O, 0x3C);
        const uint32_t fl = flagsOf(p54);
        if (reinterpret_cast<RegFn>(h2::resolveCall(0x005BF820))(fl, f3c) == 2u) {
            void* const X = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 4);
            const uint32_t x48 = h2::rd<uint32_t>(self, 0x48);
            const uint32_t xvt = h2::rd<uint32_t>(X, 0);
            const uint32_t r = ZGROUP_vf156_CallEax3(h2::rd<uint32_t>(P(xvt), 0x38), bitsOf(X), xvt, x48, o, o);
            h2::wr<uint32_t>(self, 0x48, r);
        }
    }
    h2::callThis<uint32_t>(0x005BDA10, O, h2::rd<uint32_t>(self, 8));
    enum { HEAD, TAIL, DONE } where;
    if ((a2 & 0xFFu) != 0u) {
        if (flagsOf(h2::rd<uint32_t>(O, 0x54)) & 0x100000u) {
            where = HEAD;
        } else {
            where = TAIL;
            uint32_t e = h2::rd<uint32_t>(self, 0x54);
            uint32_t last = 0u;
            if (e != 0u) {
                for (;;) {
                    if (flagsOf(h2::rd<uint32_t>(P(e), 0x54)) & 0x100000u) break;
                    last = e;
                    e = h2::callThis<uint32_t>(0x005BB070, PW(e));
                    if (e == 0u) break;
                }
                if (last != 0u) {
                    h2::callThis<uint32_t>(0x005BB0A0, O, h2::callThis<uint32_t>(0x005BB070, PW(last)));
                    h2::wr<uint32_t>(O, 0x60, last);
                    if (h2::callThis<uint32_t>(0x005BB070, O) == 0u) {
                        h2::wr<uint32_t>(self, 0x50, o);
                        h2::callThis<uint32_t>(0x005BB0A0, PW(last), o);
                    } else {
                        const uint32_t q = h2::callThis<uint32_t>(0x005BB070, O);
                        h2::wr<uint32_t>(PW(q), 0x60, o);
                        h2::callThis<uint32_t>(0x005BB0A0, PW(last), o);
                    }
                    where = DONE;
                }
            }
        }
    } else {
        where = (flagsOf(h2::rd<uint32_t>(O, 0x54)) & 0x100000u) ? HEAD : TAIL;
    }
    if (where == HEAD) {
        h2::wr<uint32_t>(O, 0x60, h2::rd<uint32_t>(self, 0x50));
        h2::callThis<uint32_t>(0x005BB0A0, O, 0u);
        const uint32_t h = h2::rd<uint32_t>(self, 0x50);
        if (h == 0u) h2::wr<uint32_t>(self, 0x54, o);
        else h2::callThis<uint32_t>(0x005BB0A0, PW(h), o);
        h2::wr<uint32_t>(self, 0x50, o);
    } else if (where == TAIL) {
        h2::callThis<uint32_t>(0x005BB0A0, O, h2::rd<uint32_t>(self, 0x54));
        h2::wr<uint32_t>(O, 0x60, 0u);
        const uint32_t t = h2::rd<uint32_t>(self, 0x54);
        if (t == 0u) {
            h2::wr<uint32_t>(self, 0x50, o);
            h2::wr<uint32_t>(self, 0x54, o);
        } else {
            h2::wr<uint32_t>(PW(t), 0x60, o);
            h2::wr<uint32_t>(self, 0x54, o);
        }
    }
    // done:
    const uint32_t cnt = h2::rd<uint32_t>(self, 0x4C);
    void* const t8 = h2::rdp(self, 8);
    h2::wr<uint32_t>(self, 0x4C, cnt + 1u);
    if (h2::rd<uint32_t>(t8, 0x3C) & 0x800u) h2::callThis<uint32_t>(0x005BC210, O, 1u);
    {
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        if (h2::rd<uint8_t>(eng, 0xBAB) != 0u && (h2::rd<uint32_t>(O, 0x3C) & 0x40000u) == 0u && (a3 & 0xFFu) != 0u) h2::callThis<uint32_t>(0x00404C80, O);
    }
    {
        const uint32_t p54 = h2::rd<uint32_t>(O, 0x54);
        if (p54 != 0u && h2::rd<uint32_t>(h2::rdp(P(p54), 0xC), 0x23) == 0x20001Cu) {
            void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t vt = h2::rd<uint32_t>(self, 0);
            const uint32_t ref = h2::callThis<uint32_t>(0x00424300, eng, o);
            reinterpret_cast<Th1>(static_cast<uintptr_t>(h2::rd<uint32_t>(P(vt), 0x24C)))(self, ref);
        }
    }
    {
        const uint32_t a = h2::callThis<uint32_t>(0x005BDA60, h2::rdp(self, 8));
        if (a != 0u) h2::vcall<uint32_t>(PW(a), 183, o);
        const uint32_t b = h2::callThis<uint32_t>(0x005BDAC0, h2::rdp(self, 8));
        if (b != 0u) h2::vcall<uint32_t>(PW(b), 181, o);
    }
    if (h2::rd<uint32_t>(O, 0x3C) & 0x40000u) {
        h2::vcall<uint32_t>(self, 154);
    } else {
        const uint32_t p54 = h2::rd<uint32_t>(O, 0x54);
        if ((flagsOf(p54) & 0x100000u) != 0u && (h2::rd<uint32_t>(P(p54), 0x30) & 0x8000u) != 0u) h2::vcall<uint32_t>(self, 154);
    }
    {
        const uint32_t p54 = h2::rd<uint32_t>(O, 0x54);
        bool call = (flagsOf(p54) & 0x800000u) != 0u;
        if (!call) call = (flagsOf(p54) & 0x100000u) != 0u && (h2::rd<uint32_t>(P(p54), 0x30) & 0x10000u) != 0u;
        if (call) h2::callThis<uint32_t>(0x00440270, self);
    }
    {
        void* const g = h2::rdp(self, 8);
        const uint32_t f = h2::rd<uint32_t>(g, 0x3C);
        if (f & 0x40040000u) {
            const uint32_t arg = (f & 0x40000u) ? bitsOf(g) : h2::callThis<uint32_t>(0x005BF250, g);
            h2::callThis<uint32_t>(0x005BB3F0, O, arg);
        }
    }
    const uint32_t e = h2::rd<uint32_t>(O, 0x3C);
    uint32_t eax = e;
    if ((e & 0x200C00u) == 0u && (e & 0x40000u) != 0u) {
        eax = h2::rd<uint32_t>(O, 0x64);
        if (eax == 0u) eax = ZGROUP_vf156_CallEax0(static_cast<uint32_t>(h2::resolveCall(0x005BE010)), o, eax);
        eax = ZGROUP_vf156_CallEax0(static_cast<uint32_t>(h2::resolveCall(0x005BE4D0)), o, eax);
    }
    return ZGROUP_vf156_CallEax1(static_cast<uint32_t>(h2::resolveCall(0x005BAA80)), o, eax, 0u);
}

} // namespace h2::impl
