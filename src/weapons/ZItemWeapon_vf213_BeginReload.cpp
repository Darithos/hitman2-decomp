// ZItemWeapon vtable slot 213 (BeginReload) -- 0x00477020 -- start the reload: reset the state, re-register the three weapon-state callbacks on the geometry objects and
// let the weapon's attached object see the new state.
//
//   uint32_t __thiscall ZItemWeapon_vf213_BeginReload(ZItemWeapon* this);          // plain RET; EAX = the result of the last call that ran (see below)
//
// 0x004746C0(this /*ECX*/, 5, 0);                                              // __thiscall, 2 stack args (RET 8), result ignored
// a = 0x00424330([g_pSysInterface]->0x98, this->0xDB);                         // GeomRefToPtr, __thiscall, 1 stack arg (full EAX on every path)
// if (a != 0) { a->vf70(w(0xE9), 4, 0); a->vf70(w(0xEB), -1, 0); a->vf70(w(0xE3), this, 0); }      // vtable +0x118, 3 stack args (RET 12); w(x) = zero-extended WORD this->x
// d = this->vf180();                                                           // vtable +0x2D0, no stack arg; EAX at the call = a's last vf70 result (0 when a == 0)
// if (d != 0 && ((d->vf115(0x200074) & 0xFF) != 0))                            // vtable +0x1CC, 1 stack arg: AL tested; EAX at the call = d's vtable pointer
//     { r = d->vf257(); if (r != 0) return r; }                                // vtable +0x404, no stack arg; EAX at the call = the vf115 result; returned as is
// b = 0x00424330([g_pSysInterface]->0x98 /*global re-read*/, this->0xDF);
// if (b == 0) return 0;                                                        // EAX = 0 (the call result tested)
// if (bit 10 of b->0x8->0x3C is SET) b->vf12();                                // `shr eax,10 ; not al ; test al,1` ; vtable +0x30, no args
// b->vf70(w(0xE9), 4, 0); b->vf70(w(0xEB), -1, 0);
// return b->vf70(w(0xE3), this, 0);                                            // the last call's EAX
//
// EAX AT THE RET: 0, the vf257 result, or the result of the last vf70 call. All of vf70 / vf180 / vf115 / vf257 are virtual methods of unknown classes that may return without writing EAX, so
// every call whose result is used (returned, tested, or fed to the next call as the EAX preload) goes through a naked thunk that preloads ECX and EAX like the original: vf70 gets EAX = the zero-
// extended word (`xor eax,eax ; mov ax,[..]`; the FIRST call of the second block has EAX = the vtable pointer, `mov eax,[edi]`), vf180 gets the EAX the vf70 chain left (or the 0x00424330 result 0), vf115 gets EAX = the vtable pointer of d, vf257 gets the vf115 result.
// 0x00424330 as everywhere (full EAX on every path); 0x004746C0's result is ignored.
// Global read: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZItemWeapon_vf213_BeginReload.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall BeginReload_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- ONE stack argument
__declspec(naked) uint32_t __stdcall BeginReload_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a3 ; push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- THREE stack arguments (RET 12)
__declspec(naked) uint32_t __stdcall BeginReload_Call3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
// a->vf70(word, a2, a3): the zero-extended word is both the first argument and the EAX at the call; returns the callee's EAX
uint32_t callVf70(const void* obj, uint32_t eaxIn, uint32_t word, uint32_t a2, uint32_t a3) {
    return BeginReload_Call3(slotFn(obj, 70), ptrBits(obj), eaxIn, word, a2, a3);
}
} // namespace

uint32_t __fastcall ZItemWeapon_vf213_BeginReload(void* self, void* /*edx*/) {
    const uint32_t me = ptrBits(self);
    h2::callThis<uint32_t>(0x004746C0, self, 5u, 0u);
    const uint32_t ref1 = h2::rd<uint32_t>(self, 0xDB);
    const uint32_t a = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref1);
    uint32_t eaxChain = a;                                                   // EAX after the first block: the 0x00424330 result (0) or the last vf70 result
    if (a != 0) {
        uint32_t w = h2::rd<uint16_t>(self, 0xE9);
        callVf70(bitsPtr(a), w, w, 4u, 0u);
        w = h2::rd<uint16_t>(self, 0xEB);
        callVf70(bitsPtr(a), w, w, 0xFFFFFFFFu, 0u);
        w = h2::rd<uint16_t>(self, 0xE3);
        eaxChain = callVf70(bitsPtr(a), w, w, me, 0u);
    }
    const uint32_t d = BeginReload_Call0(slotFn(self, 180), me, eaxChain);
    if (d != 0) {
        const uint32_t r1 = BeginReload_Call1(slotFn(bitsPtr(d), 115), d, h2::rd<uint32_t>(bitsPtr(d), 0), 0x200074u);
        if ((r1 & 0xFFu) != 0) {
            const uint32_t r2 = BeginReload_Call0(slotFn(bitsPtr(d), 257), d, r1);
            if (r2 != 0) return r2;
        }
    }
    const uint32_t ref2 = h2::rd<uint32_t>(self, 0xDF);
    const uint32_t b = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref2);
    if (b == 0) return 0u;
    const void* const bp = bitsPtr(b);
    if (((h2::rd<uint32_t>(h2::rdp(bp, 8), 0x3C) >> 10) & 1u) != 0) h2::vcall<uint32_t>(bp, 12);
    uint32_t w = h2::rd<uint16_t>(self, 0xE9);
    callVf70(bp, h2::rd<uint32_t>(bp, 0), w, 4u, 0u);                        // `mov eax,[edi]`: EAX = the vtable pointer at this call
    w = h2::rd<uint16_t>(self, 0xEB);
    callVf70(bp, w, w, 0xFFFFFFFFu, 0u);
    w = h2::rd<uint16_t>(self, 0xE3);
    return callVf70(bp, w, w, me, 0u);
}

} // namespace h2::impl
