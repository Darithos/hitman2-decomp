// ZTRACKLNKHM2 vtable slot 413 -- 0x0050AC10 -- if the geometry reference resolves to this track's own linked object, make sure flag 6 is set; otherwise detach the other object.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf413(ZTRACKLNKHM2* this, uint32_t geomRef);            // RET 4; EAX = 0, (EAX of slot 9 & ~0xFF), or (EAX of the last call & ~0xFF) | 1
//
// R = 0x00424330([0x006A8C64]->0x98, geomRef);            // GeomRefToPtr (__thiscall, 1 arg, RET 4); g_pSysInterface pointer UNCHECKED, read once
// if (R == 0) return 0;                                    // `xor al,al` with EAX = R = 0: the full EAX is 0
// if (R != this.vf309()) {                                 // slot 0x4D4/4, no args
//     R.vf177();                                           // slot 0x2C4/4, no args; EAX at the call = R's vtable pointer (`mov eax,[edi]`)
//     r = this.vf9();                                      // slot 0x24/4, no args; EAX at the call = the result of the R.vf177 call
//     return r & 0xFFFFFF00;                               // `xor al,al`: bits 8..31 = the slot-9 result
// }
// e = this.vf239(6);                                       // slot 0x3BC/4, 1 arg; EAX at the call = this's vtable pointer; only AL is tested afterwards
// if (AL(e) == 0) e = this.vf271(6, 0);                    // slot 0x43C/4, 2 args pushed as (0, 6); EAX at the call = e, EDX = this's vtable pointer
// return (e & 0xFFFFFF00) | 1;                             // `mov al,1`
//
// EAX AT THE RET: bits 8..31 come from the LAST call's result and AL is replaced, so every callee that may return without writing all of EAX needs the original's EAX at the call: ZTRACKLNKHM2
// slot 239 = 0x004709E0 (ZIKLNKOBJ_vf239) writes only AL on several paths and returns the entry EAX on the `[esi+0x1F1] == 0` path (known partial-EAX callee), slot 271 = 0x00480990 and slot 9 = 0x0043EDE0
// overwrite EAX before anything else, R's slot 177 is any class: all four calls go through naked thunks that load ECX, EAX (and EDX) exactly like the original; the lab mocks are naked
// EAX pass-throughs. 0x00424330 writes the full EAX on both paths (R is also dereferenced). Global read: 0x006A8C64 (pointer, once). Verified in the function lab
// (tests/lab/ZTRACKLNKHM2_vf413.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ecx = ecxv, eax = eaxIn, edx = edxIn, no stack arguments; returns the EAX the callee leaves
__declspec(naked) uint32_t __stdcall Vf413_CallV0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
// same with one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf413_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]       // a
        mov  ecx, [esp + 12]            // ecxv  (the push moved ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [esp + 20]            // edxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
// same with two stack arguments (callee pops 8): the C++ order a, b = top of stack first
__declspec(naked) uint32_t __stdcall Vf413_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]       // b
        push dword ptr [esp + 24]       // a
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
inline uint32_t Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf413(void* self, void* /*edx*/, uint32_t geomRef) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, geomRef);
    if (r == 0u) return 0u;
    const uint32_t selfBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t q = h2::vcall<uint32_t>(self, 309);
    if (r != q) {
        const uint32_t vtR = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);                    // mov eax,[edi]
        const uint32_t e1 = Vf413_CallV0(Slot(vtR, 177), r, vtR, 0u);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);                                                                           // mov edx,[esi]
        const uint32_t r9 = Vf413_CallV0(Slot(vt, 9), selfBits, e1, vt);
        return r9 & 0xFFFFFF00u;
    }
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0);                                                                              // mov eax,[esi]
    uint32_t e = Vf413_CallV1(Slot(vt1, 239), selfBits, vt1, 0u, 6u);
    if ((e & 0xFFu) == 0u) {
        const uint32_t vt2 = h2::rd<uint32_t>(self, 0);                                                                          // mov edx,[esi]
        e = Vf413_CallV2(Slot(vt2, 271), selfBits, e, vt2, 6u, 0u);
    }
    return (e & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
