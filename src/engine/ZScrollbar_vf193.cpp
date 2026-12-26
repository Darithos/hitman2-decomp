// ZScrollbar vtable slot 193 -- 0x004BFF30 -- set the scroll position from a point: clamp it into [this.window.limits] along the active axis, publish it and notify the window.
//
//   bool __thiscall ZScrollbar_vf193(ZScrollbar* this, float pt[2]);            // RET 4; AL = 0 / 1, bits 8..31 see below
//
// if (this->0xC8 == 0) return AL = 0;                       // `mov al,[esi+0xc8] ; test al,al ; jnz` ... `xor al,al`: bits 8..31 = the caller's EAX (entryEax)
// i = this->0xA4;  P = this->8 (pointer to an object holding floats at +0x24 + 4*i);  F = pt           (i is the axis, 0 or 1: it also indexes the 8-byte local array below)
// x87 (extended precision, PC of the live FPU; every step as in the original, in __asm):
//     s = (double)(int)this->0xC0 + P[0x24 + 4i];                  // FILD ; FADD m32
//     if (F[i] < s) { F[i] = s -> float } else if (F[i] >= s) ... : FCOMPP(s, F[i]), `test ah,5 ; jnp keep` keeps s (s > F[i], or unordered), otherwise (s < F[i]) reloads F[i];
//     F[i] = (float)(kept value)                                   // FSTP m32
//     (i, P re-read)  compare F[i] with P[i]: `test ah,5 ; jp reload`: F[i] < P[i] keeps F[i], otherwise (>=, unordered) F[i] = P[i] again; FSTP m32  (also quiets SNaNs like the FLD/FSTP pair)
// 0x005C3B70(&loc, F, this + 0xB4)                           // __fastcall-like: ECX = &loc (an 8-byte local), EDX = F, one stack arg (RET 4); loc[0] = F[0] - this->0xB4, loc[1] = F[1] - this->0xB8
// vt = this->vtable;  this->0xB4 = F[0];  this->0xB8 = F[1];                        // (the vtable is read BEFORE the two stores)
// this.vf206(loc[this->0xA4])                                // slot 0x338/4, 1 stack arg (the index is re-read)
// f = (float)(K / (double)(int)this->0xC0 * this->0xBC)       // FILD ; FDIVR m32 [0x0063B7E8] ; FMUL m32 ; FSTP m32 (stored by the original into its own argument slot, a local here)
// x = this.vf170();   vt = x->vtable;                         // slot 0x2A8/4 (the window); the vtable is read before the next calls
// S = f via 0x004BE970(&S, f); ref = 0x00424310([0x006A8C64]->0x98, this);  S2 = ref via 0x004BE970(&S2, ref)     // 4-byte stack slots, the global is read once
// r = vt[0x2C0/4 = 176](x, 0x80000, S2, S, 0);               // 4 stack args pushed as 0, S, S2, 0x80000: ZWINDOWS_vf176 (RET 0x10), d == 0 so it returns the vf178 result
// return (r & 0xFFFFFF00) | 1;                               // `mov al,1`: bits 8..31 = EAX after the call
//
// EAX: path 1 = (entryEax & 0xFFFFFF00) (second parameter `entryEax`: the hook stub passes the caller's EAX in EDX); path 2 = (r & 0xFFFFFF00) | 1. The receiver of slot 176 is the window returned by
// vf170 (4B9180: the root ZWINDOWS, slot 176 = 0x004BD200 with RET 0x10: the 4-argument signature fits); that callee overwrites EAX first thing (`mov eax,[esp+0x1c]`), so the EAX at the call
// (= &S2, a stack address, left by 0x004BE970's `mov eax,ecx`) never reaches the result, and a plain call is exact. A window class whose slot 176 returned without writing EAX would break this (none known:
// ZWINDOW's slot 176 takes 2 args, ZCONTROL's none). Limits: i other than 0/1 reads loc[i] beyond the 8-byte local (the original reads the saved registers / return address: undefined, never driven).
// Global read: 0x006A8C64 (pointer, one read). Verified in the function lab (tests/lab/ZScrollbar_vf193.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
typedef uint32_t(__thiscall* VF1)(void*, uint32_t);
typedef uint32_t(__thiscall* VF4)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void(__fastcall* Sub5C3B70)(void*, void*, void*);
}

uint32_t __fastcall ZScrollbar_vf193(void* self, uint32_t entryEax, float* pt) {
    if (rd<uint8_t>(self, 0xC8) == 0) return entryEax & 0xFFFFFF00u;
    {
        const int32_t c0 = rd<int32_t>(self, 0xC0);
        const uint32_t i = rd<uint32_t>(self, 0xA4);
        const void* const p = rdp(self, 8);
        __asm {
            mov  eax, p
            mov  ecx, i
            mov  edi, pt
            fild dword ptr c0
            fadd dword ptr [eax + ecx * 4 + 0x24]
            fld  dword ptr [edi + ecx * 4]
            fld  st(1)
            fcompp
            fnstsw ax
            test ah, 5
            jnp  keep1
            fstp st(0)
            fld  dword ptr [edi + ecx * 4]
        keep1:
            fstp dword ptr [edi + ecx * 4]
        }
    }
    uint32_t i2;
    {
        i2 = rd<uint32_t>(self, 0xA4);
        const void* const p2 = rdp(self, 8);
        __asm {
            mov  edx, p2
            mov  ecx, i2
            mov  edi, pt
            fld  dword ptr [edx + ecx * 4 + 0x24]
            lea  edx, [edx + ecx * 4 + 0x24]
            fld  dword ptr [edi + ecx * 4]
            fcompp
            fnstsw ax
            test ah, 5
            jp   reload2
            fld  dword ptr [edx]
            jmp  store2
        reload2:
            fld  dword ptr [edi + ecx * 4]
        store2:
            fstp dword ptr [edi + ecx * 4]
        }
    }
    uint32_t loc[2];
    reinterpret_cast<Sub5C3B70>(h2::resolveCall(0x005C3B70))(&loc[0], pt, static_cast<uint8_t*>(self) + 0xB4);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(self, 0)));
    const uint32_t p0 = rd<uint32_t>(pt, 0);
    wr<uint32_t>(self, 0xB4, p0);
    const uint32_t p1 = rd<uint32_t>(pt, 4);
    const uint32_t idx = rd<uint32_t>(self, 0xA4);
    wr<uint32_t>(self, 0xB8, p1);
    reinterpret_cast<VF1>(vt[206])(self, loc[idx]);
    float f;
    {
        const int32_t c0b = rd<int32_t>(self, 0xC0);
        const void* const kp = h2::gaddr(0x0063B7E8);
        const void* const bcp = static_cast<const uint8_t*>(self) + 0xBC;
        __asm {
            fild  dword ptr c0b
            mov   eax, kp
            fdivr dword ptr [eax]
            mov   ecx, bcp
            fmul  dword ptr [ecx]
            fstp  dword ptr f
        }
    }
    void* const x = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 170)));
    void** const vtx = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(x, 0)));
    uint32_t fbits;
    std::memcpy(&fbits, &f, 4);
    uint32_t s = 0;
    h2::callThis<uint32_t>(0x004BE970, &s, fbits);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    uint32_t s2 = 0;
    h2::callThis<uint32_t>(0x004BE970, &s2, ref);
    const uint32_t r = reinterpret_cast<VF4>(vtx[176])(x, 0x80000u, s2, s, 0u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
