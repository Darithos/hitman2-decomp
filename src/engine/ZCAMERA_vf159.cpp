// ZCAMERA vtable slot 159 -- 0x00435600 -- cast a ray/query from the camera through the world and write the hit {x, y, z, ref} to `out` (4 dwords); on a miss write the sum of two vectors.
//
//   uint32_t __thiscall ZCAMERA_vf159(ZCAMERA* this, float* out, uint32_t unused, uint32_t a3, float a4);   // RET 0x10; EAX: see below
//
// Frame of the original: `sub esp,0x70`: a 0x70-byte query record Q at F (F = entry ESP - 0x70); Q+0x00 = V1 (vec3), Q+0x0C = V2 (vec3), Q+0x28..0x30 = hit vector, Q+0x34 = 1.0f,
// Q+0x44 = hit ref, Q+0x6C = flag byte (0x005C5CC0(Q) sets Q+0x34 = 1.0f, Q+0x44 = 0, Q+0x6C = 1; every other byte of the record is uninitialised stack garbage in the original).
//   0x005C5CC0(Q);                                   // __thiscall, plain RET, EAX = ECX (ignored)
//   V1 = { 0, 0, a4 + this->0x60 };  this.vf34(&V1); // FLD a4 ; FADD [this+0x60] ; FSTP [Q+8]    (call [vt+0x88], 1 stack arg)
//   V2 = { 0, 0, this->0x64 };       this.vf35(&V2); // FLD [this+0x64] ; FSTP [Q+0x14]          (call [vt+0x8C], 1 stack arg; the vtable of `this` is re-read)
//   Q+0x6C = 0;                                      // mov byte ptr
//   obj = g_pSysInterface->0x98->0xAD8;              // globals: g_pSysInterface (POINTER, read unchecked); this is the "world" object whose vtable slot 177 (call [vt+0x2C4]) is called as
//   ok = obj.vf177(&Q, 0, a3, -1, 1, 1);             //   6 stack args (the callee pops them); only AL is tested
//   if (ok(AL)) {
//       if (0x00424320(g_pSysInterface->0x98 /*re-read*/, Q+0x44) != 0) {            // GeomRefToBasePtr, __thiscall 1 stack arg; the test is on the FULL EAX
//           out[0] = FLD/FSTP(Q+0x28);  out[1] = Q+0x2C;  out[2] = Q+0x30;  out[3] = Q+0x44;      // out[0] goes through the x87 (a signalling NaN comes out quiet)
//           return `mov al,1` on top of EAX = out;      // (out & 0xFFFFFF00) | 1
//       }
//   }
//   // miss: out[i] = V1[i] + V2[i] (x87 FLD / FADD m32 / FSTP m32 on the post-call values of V1, V2), then `xor al,al` on top of EAX = &V2 (a STACK address: entry ESP - 0x64)
//   return (entryESP - 0x64) & 0xFFFFFF00;
//
// EAX AT THE RET: hit: (out & 0xFFFFFF00) | 1; miss: (the address of the original's stack local V2, F + 0x0C = entry ESP - 0x64) with the low byte cleared. That stack address is reproduced from
// _AddressOfReturnAddress() (= entry ESP); the lab checks it relative to the entry ESP of each side (EspThunk), see the test. No call result reaches EAX (EAX is overwritten after the last call
// on every path); vf177's result is only tested in AL, 0x00424320 -> 0x00428400 writes the full EAX on all its paths.
// The record is zero-initialised here (the original leaves it as garbage; both versions hand the real callee a record of 0x70 bytes, the size of the original's frame region, a bit more
// is reserved for safety). x87 sequences are in __asm so the live precision control and NaN payload behaviour are the original's.
// Global reads: 0x006A8C64 (pointer, twice). Verified in the function lab (tests/lab/ZCAMERA_vf159.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf159(void* self, void* /*edx*/, void* out, uint32_t /*unused*/, uint32_t a3, uint32_t a4Bits) {
    const uint32_t entryEsp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(_AddressOfReturnAddress()));
    alignas(16) uint8_t q[0x80] = {};                           // the original's record: 0x70 bytes (+ safety margin)
    uint8_t* const Q = q;
    h2::callThis<uint32_t>(0x005C5CC0, Q);
    {
        const uint8_t* const p60 = static_cast<const uint8_t*>(self) + 0x60;
        uint8_t* const z1 = Q + 8;
        __asm {
            fld   dword ptr [a4Bits]
            mov   eax, p60
            fadd  dword ptr [eax]
            mov   eax, z1
            fstp  dword ptr [eax]
        }
        h2::wr<uint32_t>(Q, 0, 0u);
        h2::wr<uint32_t>(Q, 4, 0u);
    }
    h2::vcall<uint32_t>(self, 34, static_cast<void*>(Q));
    {
        const uint8_t* const p64 = static_cast<const uint8_t*>(self) + 0x64;
        uint8_t* const z2 = Q + 0x14;
        __asm {
            mov   eax, p64
            fld   dword ptr [eax]
            mov   eax, z2
            fstp  dword ptr [eax]
        }
        h2::wr<uint32_t>(Q, 0x0C, 0u);
        h2::wr<uint32_t>(Q, 0x10, 0u);
    }
    h2::vcall<uint32_t>(self, 35, static_cast<void*>(Q + 0x0C));
    h2::wr<uint8_t>(Q, 0x6C, 0u);
    void* const world = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x98), 0xAD8);
    const uint32_t ok = h2::vcall<uint32_t>(world, 177, static_cast<void*>(Q), 0u, a3, 0xFFFFFFFFu, 1u, 1u);
    if ((ok & 0xFFu) != 0u) {
        const uint32_t ref = h2::rd<uint32_t>(Q, 0x44);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        if (h2::callThis<uint32_t>(0x00424320, helper, ref) != 0u) {
            uint8_t* const o = static_cast<uint8_t*>(out);
            const uint8_t* const hx = Q + 0x28;
            __asm {
                mov   eax, hx
                fld   dword ptr [eax]
                mov   eax, o
                fstp  dword ptr [eax]
            }
            const uint32_t y = h2::rd<uint32_t>(Q, 0x2C);
            const uint32_t z = h2::rd<uint32_t>(Q, 0x30);
            h2::wr<uint32_t>(o, 4, y);
            h2::wr<uint32_t>(o, 8, z);
            h2::wr<uint32_t>(o, 12, h2::rd<uint32_t>(Q, 0x44));
            return (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)) & 0xFFFFFF00u) | 1u;
        }
    }
    {
        uint8_t* const o = static_cast<uint8_t*>(out);
        const uint8_t* const v1 = Q;
        const uint8_t* const v2 = Q + 0x0C;
        __asm {
            mov   edx, v1
            mov   ecx, o
            mov   eax, v2
            fld   dword ptr [edx]
            fadd  dword ptr [eax]
            fld   dword ptr [edx + 4]
            fadd  dword ptr [eax + 4]
            fld   dword ptr [edx + 8]
            fadd  dword ptr [eax + 8]
            fxch  st(2)
            fstp  dword ptr [ecx]
            fstp  dword ptr [ecx + 4]
            fstp  dword ptr [ecx + 8]
        }
    }
    return (entryEsp - 0x64u) & 0xFFFFFF00u;
}

} // namespace h2::impl
