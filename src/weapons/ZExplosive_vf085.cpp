// ZExplosive vtable slot 85 -- 0x005045B0 -- per-frame update of the explosive: arm the fuse (store the detonation time), fire the timed action and the delayed action.
//
//   uint32_t __thiscall ZExplosive_vf085(ZExplosive* this /*, EAX = caller's EAX*/);     // plain RET, no stack args; RETURNS EAX: see below (never a clean value)
//
// flags (bytes of this): b18 "armed", b19 "trigger now", b1a, b1b "fuse started", b1d "pending";  t32 = dword this+0x32 (detonation time), t2e = dword this+0x2E, f26 = float this+0x26
// sys = [0x006A8C64] (g_pSysInterface, global POINTER used unchecked); clock = sys->0x38 (a signed dword).
//
// if (!b19) {
//     if (b18 && !b1b) {
//         A = this.vf9();  B = A.vf180();                                  (vtable +0x24 / +0x2D0: a chain of objects; EAX at each call = the receiver pointer, see below)
//         if (!B || !(uint8_t)B.vf115(0x00200073)) {                       (vtable +0x1CC, 1 stack arg; only AL tested)
//             this->0x1B = 1;
//             if (&this->0x32 != &saved-ECX-slot) this->0x32 = clock - __ftol(f26 * [0x0063BC1C]);   (FLD m32 / FMUL m32 / __ftol 0x005A145C, EAX = the low dword)
//             A2 = this.vf9();  B2 = A2.vf177();  B2.vf186(0);             (vtable +0x24 / +0x2C4 / +0x2E8)
//         }
//     }
//     if (!b19) {                                                          (b19 re-read)
//         if (b18 && b1b && clock >= (int)this->0x32) {                    (signed compares; the clock is read BEFORE this->0x32)
//             0x00504750(this);                                            (__thiscall, no args)
//             if (b1a) { H = this.vf9(); if ((uint8_t)H.vf115(0x001007D1)) H.vf127(1); }
//         }
//     }
// }
// if (b19 [re-read] ...) {
//     v = (int)this->0x2E;  if (v > 0 && clock >= v) 0x00504C50(this);     (__thiscall, no args; reached from the b19 test AND from the very first b19 test)
// }
// if (b1d) { 0x00504810(this);  this->0x1D = 0; }                          (__thiscall, no args)
//
// EAX AT THE RET (entry-EAX + callee-EAX): the original keeps no result in EAX on purpose: every `mov al,[this+0x..]` rewrites ONLY AL, so bits 8..31 are whatever the last full write
// left, and on the path without any call EAX = (entryEax & 0xFFFFFF00) | b1d. The function is reproduced with an explicit `eax` variable that follows every EAX write of the original
// (mov al = low byte only; mov eax,[..] = full; each call result = full; the ftol result), see the code. The `lea eax,[esp+8]` stack address is overwritten by the ftol result on every
// reachable path (only the alias case below keeps it, and only until the `mov eax,[esi]` right after).
// CALLEE-EAX: every call whose result stays in EAX (or is tested / dereferenced) goes through a naked preload thunk that loads ECX and EAX exactly like the original
// (ZExplosive_vf085_CallEax0 / CallEax1): vf9 (EAX = the vtable pointer / the pending EAX), vf180 and vf177 (EAX = ECX = the receiver), vf115 (EAX = ECX / the vtable pointer), vf186(0) (EAX = the
// receiver), vf127(1) (EAX = vf115's result), and the three direct callees 0x00504750 (EAX = sys), 0x00504C50 (EAX = the dword t2e), 0x00504810 (EAX = (EAX & ~0xFF) | b1d). The lab mocks are
// naked pass-throughs that sometimes return their entry EAX unchanged.
// x87: `fld dword [this+0x26]; fmul dword [0x63BC1C]; call __ftol` is executed by the same instructions in a naked helper (the float bits are first copied as integers, so a signalling NaN
// is loaded by FLD exactly as in the original); __ftol is called for real in the game (mocked in the lab, the mock pops ST0 with an 80-bit FSTP and logs it).
// ALIAS case (this+0x32 == the original's saved-ECX slot, i.e. the object sits on the stack right below the caller): the check is reproduced with _AddressOfReturnAddress() - 4 and skips
// the store, but the original's own `push ecx / push esi / push edi` slots overwrite the object's bytes there and a C++ frame cannot copy those writes; that case is NOT driven in the lab.
// Globals: 0x006A8C64 (pointer, read unchecked 3 times, `sys->0x38` only), 0x0063BC1C (.rdata float constant, read with h2::g). Verified in the function lab (tests/lab/ZExplosive_vf085.cpp).
// Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method WITHOUT stack arguments
__declspec(naked) uint32_t __stdcall ZExplosive_vf085_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument
__declspec(naked) uint32_t __stdcall ZExplosive_vf085_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// fld dword [fbits] ; fmul dword [kbits] ; call fnFtol   (__ftol pops ST0 and returns the low dword in EAX)
__declspec(naked) uint32_t __stdcall ZExplosive_vf085_MulFtol(uintptr_t fnFtol, uint32_t fbits, uint32_t kbits) {
    __asm {
        fld   dword ptr [esp + 8]
        fmul  dword ptr [esp + 12]
        mov   eax, [esp + 4]
        call  eax
        ret   12
    }
}
uint32_t slotFn(uint32_t obj, unsigned slot) {                           // the function pointer in slot `slot` of the vtable of the object `obj`
    const uint32_t vt = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);
    return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4);
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t setAl(uint32_t eax, uint32_t al) { return (eax & 0xFFFFFF00u) | (al & 0xFFu); }
} // namespace

uint32_t __fastcall ZExplosive_vf085(void* self, uint32_t entryEax) {
    const uint32_t savedEcxSlot = bits(_AddressOfReturnAddress()) - 4u;      // the original's `push ecx` slot (entry ESP - 4)
    const uint32_t me = bits(self);
    uint32_t eax = entryEax;
    uint32_t t, vt, a, b, c, v, edi, f;

    t = rd<uint8_t>(self, 0x19);  eax = setAl(eax, t);                       // mov al,[esi+0x19]
    if (t != 0u) goto L69a;
    t = rd<uint8_t>(self, 0x18);  eax = setAl(eax, t);
    if (t == 0u) goto L63b;
    t = rd<uint8_t>(self, 0x1B);  eax = setAl(eax, t);
    if (t != 0u) goto L63b;
    vt = rd<uint32_t>(self, 0);                                              // mov eax,[esi]
    eax = vt;
    a = ZExplosive_vf085_CallEax0(slotFn(me, 9), me, eax);                   // call [eax+0x24]
    eax = a;
    b = ZExplosive_vf085_CallEax0(slotFn(a, 180), a, eax);                   // mov edx,[eax] ; mov ecx,eax ; call [edx+0x2D0]
    eax = b;
    if (b != 0u) {
        c = ZExplosive_vf085_CallEax1(slotFn(b, 115), b, eax, 0x00200073u);  // mov edx,[eax] ; push ; mov ecx,eax ; call [edx+0x1CC]
        eax = c;
        if ((c & 0xFFu) != 0u) goto L63b;
    }
    edi = me + 0x32u;                                                        // lea edi,[esi+0x32]
    eax = savedEcxSlot;                                                      // lea eax,[esp+8]
    wr<uint8_t>(self, 0x1B, 1);                                              // (after the cmp, before the jz)
    if (edi != savedEcxSlot) {
        const uint32_t fbits = rd<uint32_t>(self, 0x26);
        const uint32_t kbits = h2::g<uint32_t>(0x0063BC1C);
        f = ZExplosive_vf085_MulFtol(h2::resolveCall(0x005A145C), fbits, kbits);
        eax = f;
        const uint32_t clock = rd<uint32_t>(h2::gp(0x006A8C64), 0x38);       // mov ecx,[0x6A8C64] ; mov edx,[ecx+0x38]
        wr<uint32_t>(self, 0x32, clock - f);                                 // sub edx,eax ; mov [edi],edx
    }
    vt = rd<uint32_t>(self, 0);                                              // mov eax,[esi]
    eax = vt;
    a = ZExplosive_vf085_CallEax0(slotFn(me, 9), me, eax);                   // mov ecx,esi ; call [eax+0x24]
    eax = a;
    b = ZExplosive_vf085_CallEax0(slotFn(a, 177), a, eax);                   // call [edx+0x2C4]
    eax = b;
    c = ZExplosive_vf085_CallEax1(slotFn(b, 186), b, eax, 0u);               // push 0 ; call [edx+0x2E8]
    eax = c;
L63b:
    t = rd<uint8_t>(self, 0x19);  eax = setAl(eax, t);
    if (t != 0u) goto L69a;
    t = rd<uint8_t>(self, 0x18);  eax = setAl(eax, t);
    if (t == 0u) goto L693;
    t = rd<uint8_t>(self, 0x1B);  eax = setAl(eax, t);
    if (t == 0u) goto L693;
    {
        void* const sys = h2::gp(0x006A8C64);                                // mov eax,[0x6A8C64]
        eax = bits(sys);
        const int32_t clock = rd<int32_t>(sys, 0x38);                        // mov ecx,[eax+0x38]
        const int32_t due = rd<int32_t>(self, 0x32);                         // cmp ecx,[esi+0x32]
        if (clock < due) goto L693;
    }
    eax = ZExplosive_vf085_CallEax0(h2::resolveCall(0x00504750), me, eax);
    t = rd<uint8_t>(self, 0x1A);  eax = setAl(eax, t);
    if (t == 0u) goto L693;
    vt = rd<uint32_t>(self, 0);                                              // mov edx,[esi] ; mov ecx,esi ; call [edx+0x24]  (EAX = the pending EAX)
    edi = ZExplosive_vf085_CallEax0(slotFn(me, 9), me, eax);
    vt = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(edi)), 0);   // mov eax,[edi]
    eax = vt;
    c = ZExplosive_vf085_CallEax1(slotFn(edi, 115), edi, eax, 0x001007D1u);  // push ; mov ecx,edi ; call [eax+0x1CC]
    eax = c;
    if ((c & 0xFFu) == 0u) goto L693;
    eax = ZExplosive_vf085_CallEax1(slotFn(edi, 127), edi, eax, 1u);         // mov edx,[edi] ; push 1 ; call [edx+0x1FC]
L693:
    t = rd<uint8_t>(self, 0x19);  eax = setAl(eax, t);
    if (t == 0u) goto L6b3;
L69a:
    v = rd<uint32_t>(self, 0x2E);                                            // mov eax,[esi+0x2E]
    eax = v;
    if (static_cast<int32_t>(v) <= 0) goto L6b3;
    {
        void* const sys = h2::gp(0x006A8C64);                                // mov ecx,[0x6A8C64] ; cmp [ecx+0x38],eax
        if (rd<int32_t>(sys, 0x38) < static_cast<int32_t>(v)) goto L6b3;
    }
    eax = ZExplosive_vf085_CallEax0(h2::resolveCall(0x00504C50), me, eax);
L6b3:
    t = rd<uint8_t>(self, 0x1D);  eax = setAl(eax, t);
    if (t == 0u) return eax;
    eax = ZExplosive_vf085_CallEax0(h2::resolveCall(0x00504810), me, eax);
    wr<uint8_t>(self, 0x1D, 0);
    return eax;
}

} // namespace h2::impl
