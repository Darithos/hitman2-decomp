// ZTRACKLNKHM2 vtable slot 380 -- 0x0050AD40 -- (re)initialise a track-link actor: make sure its referenced geometry object exists and is set up, then run a fixed chain of virtual
// set-up methods, register two engine messages through virtual slots 383 / 72, and TAIL-CALL slot 408.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf380(ZTRACKLNKHM2* this);        // RET 0; EAX = the result of the tail-called slot 408 (see below)
//
// Notation: eng = [[0x006A8C64]+0x98] (g_pSysInterface -> engine data base), re-read for every call; vtS = [this] (re-read at every virtual call, see the numbered reads); X = geometry object.
// Every call below is a call through a NAKED preload thunk: EAX at the call is what the original has there (callee-EAX rule: results are threaded call to call, and the ones that are loaded
// again (mov eax,[..]) restart the chain). `E=` names the EAX at each call.
//   A = [this+0x75A];  X = 0x00424330(eng, A)      [E = A; RET 4; GeomRefToPtr, result kept in EDI]
//   [this+0x7A4] &= 0xFB (byte; read AFTER the call above, written before the next one);   vf243 (call [[this]+0x3CC], no args)  [E = X]
//   if ([this+0x75E] != 0 && [this+0x75A] == 0) {                                    // both fields re-read after vf243
//       r = 0x0050A990(this) [RET 0, E = 0];  [this+0x75A] = r;
//       X = 0x00424330(eng, r)  [E = [0x006A8C64] (the sys pointer was loaded into EAX just before)];
//       if (X != 0) X->vf171(1, 0)  [call [[X]+0x2AC], 2 args, E = X result above];
//   }
//   if (X != 0) {
//       al = X->vf115(0x001007D2)  [call [[X]+0x1CC], E = [X] (vtable)];                // only AL tested
//       if (al) { vt = [X] (EBX); r7 = call [vt+0x340] (X) [E = the vf115 result];  call [vt+0x33C] (X, r7) [E = r7];  X->vf205(1) [call [[X]+0x334], vtable re-read, E = the vf207 result]; }
//   }
//   r10 = this->vf403() [call [[this]+0x64C], E = vtable];   r11 = 0x0046A670(this) [RET 0, E = r10];
//   ev = [this] (EDI, read BEFORE the next call and used for vf72 below);  A1 = 0x00424310(eng, this) [RET 4, GeomPtrToRef, E = r11]
//   B1 = 0x004206E0(eng, 0x0068837C, 0, 0x0068E0BC, 0x38F) [RET 16, E = A1; the FULL EAX is used (the callee returns a ushort but its upper EAX bits are passed on)]
//   C1 = [[this]+0x5FC](this) [slot 383, NO arguments: the real 0x00463AB0 is RET 0; vtable re-read, E = vtable. The pushed A1 and B1 stay on the stack for the slot-72 call]
//   D1 = 0x00424330(eng, C1) [E = C1];   r16 = [ev+0x120](this, D1, B1, A1) [slot 72 through the vtable value read BEFORE A1, E = D1; THREE arguments: the real 0x0043E420 is RET 0xC]
//   ev2 = [this] (EDI);  A2 = 0x00424310(eng, this) [E = r16];  B2 = 0x004206E0(eng, 0x0068836C, 0, 0x0068E0BC, 0x392) [E = [0x006A8C64]]
//   C2 = [[this]+0x5FC](this) [vtable re-read after B2, E = B2];   D2 = 0x00424330(eng, C2) [E = [0x006A8C64]];   r21 = [ev2+0x120](this, D2, B2, A2) [E = D2]
// 2026-11-18: read before as slot383(this, B, A) + slot72(this, D). The pops add up the same, so the lab (whose mocks shared the reading) passed. In the game the 2-argument thunk
// around the RET 0 slot 383 returned into the pushed B1 (the message id 001A01A5): the privileged-instruction crash at EIP=001A01A5 with EDX=00463AB0, 7 of 7 Shogun Showdown crashes
// of sessions zf-b1 / zf-b2 and most likely the Kirov Park ones (zf-c, 001A01A7). Same misreading as ZTRACKLNKHM2_vf381 (fixed the same day).
//   [this+0x7A3] |= 0x20 (byte, read after the slot-72 call, vtable read at the same time, written before the next call)
//   this->vf404(0) [call [vt+0x650], E = r21];   r23 = this->vf366(1) [call [[this]+0x5B8], E = vtable];   this->vf367() [call [[this]+0x5BC], E = r23];
//   return this->vf408() [`jmp [[this]+0x660]`: a tail jump, ECX = this, no stack args, EAX at the jump = the vtable pointer; the target's EAX is ours; here an ordinary call through a thunk].
//
// EAX AT THE RET: the result of the slot-408 target, untouched. The callee may return without writing all of EAX, handing back the vtable pointer it was entered with: the thunk loads EAX = vtable.
// The original's stack leaks nothing (the pushed A / B are the third / second arguments of the slot-72 calls, popped by their RET 0xC). The slot-408 target must be RET 0 (it is tail-jumped with an
// empty argument list): not checked by the lab (mock). Slots 383 / 72 / 403 / 404 / 366 / 367 / 408 / 243 are the receiver class family; 171 / 115 / 208 / 207 / 205 are called on X (any class).
// Unchecked by the lab: the real targets of every slot and direct callee (mocked); FPU / SEH state; ESP-relative effects of the original's own temporaries.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf380.cpp). Not hooked into the game.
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
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
inline uint32_t slot(const void* vt, uintptr_t off) { return rd<uint32_t>(vt, off); }

// Preload thunks: ECX = ecxv, EAX = eaxIn at the call, n stack arguments, callee pops them (thiscall RET 4n).
__declspec(naked) uint32_t __stdcall Trk_CallE0(uint32_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
__declspec(naked) uint32_t __stdcall Trk_CallE1(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
__declspec(naked) uint32_t __stdcall Trk_CallE2(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
__declspec(naked) uint32_t __stdcall Trk_CallE3(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
__declspec(naked) uint32_t __stdcall Trk_CallE4(uint32_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        mov  eax, [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf380(void* self, void* /*edx*/) {
    const uint32_t me = A(self);
    const uint32_t geomRefToPtr = h2::resolveCall(0x00424330);
    const uint32_t geomPtrToRef = h2::resolveCall(0x00424310);
    const uint32_t regMsg = h2::resolveCall(0x004206E0);
    const uint32_t a0 = rd<uint32_t>(self, 0x75A);
    uint32_t x = Trk_CallE1(geomRefToPtr, A(rdp(h2::gp(0x006A8C64), 0x98)), a0, a0);           // EDI = X
    {
        const uint8_t cl = rd<uint8_t>(self, 0x7A4);
        const void* const vt = rdp(self, 0);
        wr<uint8_t>(self, 0x7A4, static_cast<uint8_t>(cl & 0xFBu));
        Trk_CallE0(slot(vt, 0x3CC), me, x);
    }
    if (rd<uint32_t>(self, 0x75E) != 0u && rd<uint32_t>(self, 0x75A) == 0u) {
        const uint32_t r3 = Trk_CallE0(h2::resolveCall(0x0050A990), me, 0u);
        wr<uint32_t>(self, 0x75A, r3);
        const void* const sys = h2::gp(0x006A8C64);
        x = Trk_CallE1(geomRefToPtr, A(rdp(sys, 0x98)), A(sys), r3);
        if (x != 0u) {
            const void* const vt = rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(x)), 0);
            Trk_CallE2(slot(vt, 0x2AC), x, x, 1u, 0u);
        }
    }
    if (x != 0u) {
        const void* const xo = reinterpret_cast<const void*>(static_cast<uintptr_t>(x));
        const void* const vt = rdp(xo, 0);
        const uint32_t r6 = Trk_CallE1(slot(vt, 0x1CC), x, A(vt), 0x001007D2u);
        if ((r6 & 0xFFu) != 0u) {
            const void* const ebx = rdp(xo, 0);
            const uint32_t r7 = Trk_CallE0(slot(ebx, 0x340), x, r6);
            const uint32_t r8 = Trk_CallE1(slot(ebx, 0x33C), x, r7, r7);
            const void* const vt2 = rdp(xo, 0);
            Trk_CallE1(slot(vt2, 0x334), x, r8, 1u);
        }
    }
    const void* vt = rdp(self, 0);
    const uint32_t r10 = Trk_CallE0(slot(vt, 0x64C), me, A(vt));
    const uint32_t r11 = Trk_CallE0(h2::resolveCall(0x0046A670), me, r10);
    const void* const ecxEng1 = rdp(h2::gp(0x006A8C64), 0x98);
    const void* const ev = rdp(self, 0);                                                        // EDI: used for the slot-72 call below
    const uint32_t a1 = Trk_CallE1(geomPtrToRef, A(ecxEng1), r11, me);
    const uint32_t b1 = Trk_CallE4(regMsg, A(rdp(h2::gp(0x006A8C64), 0x98)), a1, G(0x0068837C), 0u, G(0x0068E0BC), 0x38Fu);
    vt = rdp(self, 0);
    const uint32_t c1 = Trk_CallE0(slot(vt, 0x5FC), me, A(vt));
    const uint32_t d1 = Trk_CallE1(geomRefToPtr, A(rdp(h2::gp(0x006A8C64), 0x98)), c1, c1);
    const uint32_t r16 = Trk_CallE3(slot(ev, 0x120), me, d1, d1, b1, a1);
    const void* const engB = rdp(h2::gp(0x006A8C64), 0x98);
    const void* const ev2 = rdp(self, 0);
    const uint32_t a2 = Trk_CallE1(geomPtrToRef, A(engB), r16, me);
    const void* const sys2 = h2::gp(0x006A8C64);
    const uint32_t b2 = Trk_CallE4(regMsg, A(rdp(sys2, 0x98)), A(sys2), G(0x0068836C), 0u, G(0x0068E0BC), 0x392u);
    const void* const vt6 = rdp(self, 0);
    const uint32_t c2 = Trk_CallE0(slot(vt6, 0x5FC), me, b2);
    const void* const sys3 = h2::gp(0x006A8C64);
    const uint32_t d2 = Trk_CallE1(geomRefToPtr, A(rdp(sys3, 0x98)), A(sys3), c2);
    const uint32_t r21 = Trk_CallE3(slot(ev2, 0x120), me, d2, d2, b2, a2);
    const uint8_t bl = rd<uint8_t>(self, 0x7A3);
    const void* const vt7 = rdp(self, 0);
    wr<uint8_t>(self, 0x7A3, static_cast<uint8_t>(bl | 0x20u));
    Trk_CallE1(slot(vt7, 0x650), me, r21, 0u);
    const void* const vt8 = rdp(self, 0);
    const uint32_t r23 = Trk_CallE1(slot(vt8, 0x5B8), me, A(vt8), 1u);
    const void* const vt9 = rdp(self, 0);
    Trk_CallE0(slot(vt9, 0x5BC), me, r23);
    const void* const vt10 = rdp(self, 0);
    return Trk_CallE0(slot(vt10, 0x660), me, A(vt10));
}

} // namespace h2::impl
