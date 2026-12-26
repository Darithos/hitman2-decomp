// ZTRACKLNKHM2 vtable slot 412 -- 0x0050ABC0 -- if a geometry reference resolves, make sure flag 8 is set on this (vf239 tests it, vf271 sets it); returns 1.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf412(ZTRACKLNKHM2* this, uint32_t geomRef);         // RET 4; EAX = 0, or (EAX of the last virtual call & ~0xFF) | 1
//
// obj = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, geomRef);     // GeomRefToPtr, __thiscall, 1 stack arg
// if (!obj) return 0;                                               // `xor al,al` with EAX = obj = 0: the full EAX is 0
// if (!this.vf239(8)) this.vf271(8, geomRef);                       // vtable +0x3BC (1 stack arg) / +0x43C (2 stack args); each slot reads the vtable pointer of this again
// return <EAX of the last virtual call> with AL = 1;                // `mov al,1`: EAX bits 8..31 are whatever the last call left
// Callee-EAX: the two virtual calls go through preload thunks (CallV1/CallV2) that load ECX, EAX and EDX like the original (slot 239: EAX = obj, EDX = vtable; slot 271: EAX = the
// vtable pointer re-read from this), because a method of any class in the ZTRACKLNKHM2 family may leave bits 8..31 of EAX untouched; the lab mocks are naked EAX pass-throughs.
// 0x00424330 writes the full EAX on both paths. Global read: 0x006A8C64 (pointer, read once).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf412.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4); returns the EAX the callee leaves
__declspec(naked) uint32_t __stdcall Vf412_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]       // a
        mov  ecx, [esp + 12]            // ecxv  (each push moves ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [esp + 20]            // edxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
// same with two stack arguments (callee pops 8): the C++ argument order a, b = top of stack first
__declspec(naked) uint32_t __stdcall Vf412_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b) {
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
inline uint32_t Vf412_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf412(void* self, void* /*edx*/, uint32_t geomRef) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, eng, geomRef);
    if (!obj) return 0u;
    const uint32_t selfBits = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0);                                        // mov edx,[esi]
    uint32_t e = Vf412_CallV1(Vf412_Slot(vt1, 239), selfBits, obj, vt1, 8u);
    if ((e & 0xFFu) == 0) {
        const uint32_t vt2 = h2::rd<uint32_t>(self, 0);                                    // mov eax,[esi]: read again
        e = Vf412_CallV2(Vf412_Slot(vt2, 271), selfBits, vt2, vt1, 8u, geomRef);
    }
    return (e & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
