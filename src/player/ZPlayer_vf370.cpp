// ZPlayer vtable slot 370 -- 0x0045EC90 -- clear two fields of the object at this+0x6C; unless 0x0045D830 says yes, ask the current hand object (vf386) for a handle + float
// (its vf9), hand them on through this.vf140 and finally run this.vf368 unless the hand reports (vf10) that it is busy.
//
//   uint32_t __thiscall ZPlayer_vf370(ZPlayer* this, void* a1, void* a2, void* a3, void* a4);   // RET 16; EAX: see below (a1..a4 are only forwarded to the hand's vf9)
//
// p = this->dword[0x6C];  p->dword[0x5D] = 0;  p->dword[0x241] = 0;                               // unaligned dword stores; the pointer is read BEFORE the call below
// r = callThis(0x0045D830, this);   if ((r & 0xFF) != 0) return r;                                // __thiscall, RET 0
// uint32_t L0 = 0;                                                                                // the original's single 4-byte local (push ecx), its address goes to vf9
// h1 = this.vf386(this->dword[0x9B1]);                                                            // slot 386 = [vtable+0x608], RET 4: returns the hand object
// F  = h1.vf9(&L0, a1, a2, a3, a4);                                                               // slot 9 = [vtable+0x24], RET 0x14, the result is a FLOAT in ST0 (stored with FSTP m32 into F's bits)
// if (L0 == 0) return <vf9's EAX>;   if (this->dword[0x440] & 0x40000) return <vf9's EAX>;
// h2 = this.vf386(this->dword[0x9B1]);   vt = this->dword[0] (read here and used for vf140 below, NOT re-read);   L0 is re-read
// F2 = h2.vf12(L0);                                                                               // slot 12 = [vtable+0x30], RET 4 (one argument), FLOAT in ST0
// vt[140](this, L0, F, F2, 0, 0);                                                                 // slot 140 = [vtable+0x230], RET 0x14 (the zeros were pushed before the vf12 call; EAX is dead after it)
// h3 = this.vf386(this->dword[0x9B1]);   if ((h3.vf10() & 0xFF) != 0) return <vf10's EAX>;       // slot 10 = [vtable+0x28], no stack arguments
// return this.vf368(F);                                                                           // slot 368 = [vtable+0x5C0], RET 4; F is passed as the raw float bits; vtable re-read
//
// EAX AT THE RET: every path returns the EAX of the LAST call it made: 0x0045D830's, vf9's (a float function; the hand pointer h1 is in EAX at the call -- `mov ecx,eax` -- so a callee
// that never touches EAX hands it back), vf10's (EAX = the hand pointer h3 at the call) or vf368's (EAX = this->vtable at the call). A C++ call cannot choose EAX, so those three calls are
// inline-asm blocks that load EAX exactly like the original and take it back after the call. The float results go through FSTP in the same blocks (bit-exact, including NaNs).
// Verified in the function lab (tests/lab/ZPlayer_vf370.cpp), also at x87 precision control 24 / 53 / 64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf370(void* self, void* /*edx*/, void* a1, void* a2, void* a3, void* a4) {
    void* const p6C = rdp(self, 0x6C);
    wr<uint32_t>(p6C, 0x5D, 0u);
    wr<uint32_t>(p6C, 0x241, 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x0045D830, self);
    if ((r & 0xFFu) != 0u) return r;

    volatile uint32_t L0 = 0u;                               // the original's 4-byte local at [esp-4]; vf9 writes it through the pointer
    void* const h1 = h2::vcall<void*>(self, 386, rd<uint32_t>(self, 0x9B1));
    uint32_t args[5] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&L0)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)),
                        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a3)),
                        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a4))};
    uint32_t* const pargs = args;
    uint32_t fbits;
    uint32_t eax9;
    __asm {
        mov   ecx, h1                                        // C variables are read BEFORE the pushes (the compiler may address them relative to ESP)
        mov   edx, pargs
        push  dword ptr [edx + 16]                           // a4
        push  dword ptr [edx + 12]                           // a3
        push  dword ptr [edx + 8]                            // a2
        push  dword ptr [edx + 4]                            // a1
        push  dword ptr [edx]                                // &L0
        mov   eax, ecx                                       // EAX = the hand pointer at the call, as in the original
        mov   edx, dword ptr [eax]
        call  dword ptr [edx + 0x24]                         // h1.vf9(&L0, a1, a2, a3, a4), RET 0x14, float in ST0
        fstp  dword ptr [fbits]
        mov   eax9, eax
    }
    if (L0 == 0u) return eax9;
    if ((rd<uint32_t>(self, 0x440) & 0x40000u) != 0u) return eax9;

    void* const h2o = h2::vcall<void*>(self, 386, rd<uint32_t>(self, 0x9B1));
    const uint32_t l0b = L0;                                 // re-read after the call
    const uint32_t vtThis = rd<uint32_t>(self, 0);           // EBX in the original: kept across the vf12 call, used for vf140
    uint32_t f2bits;
    __asm {
        mov   eax, l0b
        mov   ecx, h2o
        mov   edx, dword ptr [ecx]
        push  eax
        call  dword ptr [edx + 0x30]                         // h2.vf12(L0), RET 4, float in ST0
        fstp  dword ptr [f2bits]
    }
    const uint32_t l0c = L0;                                 // re-read after the call
    reinterpret_cast<void(__thiscall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(
        reinterpret_cast<void* const*>(static_cast<uintptr_t>(vtThis))[140])(self, l0c, fbits, f2bits, 0u, 0u);

    void* const h3 = h2::vcall<void*>(self, 386, rd<uint32_t>(self, 0x9B1));
    uint32_t eax10;
    __asm {
        mov   ecx, h3
        mov   eax, ecx                                       // EAX = the hand pointer at the call
        mov   edx, dword ptr [eax]
        call  dword ptr [edx + 0x28]                         // h3.vf10(), no stack arguments
        mov   eax10, eax
    }
    if ((eax10 & 0xFFu) != 0u) return eax10;
    uint32_t eax368;
    __asm {
        mov   edx, fbits
        mov   ecx, self
        mov   eax, dword ptr [ecx]                           // EAX = the vtable pointer at the call, re-read
        push  edx
        call  dword ptr [eax + 0x5C0]                        // this.vf368(F), RET 4
        mov   eax368, eax
    }
    return eax368;
}

} // namespace h2::impl
