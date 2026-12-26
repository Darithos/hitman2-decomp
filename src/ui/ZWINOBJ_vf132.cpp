// ZWINOBJ vtable slot 132 -- 0x004BAB50 -- screen-space hit test: project the point a2 (+offset) through 0x004BA7E0 into view space L2, build the box M = (O30 + L2) - O40,
// N = (O30 + L2) + O40, and when the point lies inside the box ranges (x, y) and in front of the limit a1->0xC, fill the result record a1 = { handle, L2.x, L2.y, L2.z }.
//
//   uint32_t __thiscall ZWINOBJ_vf132(ZWINOBJ* this, ZHitRec* a1, const float* a2, uint32_t a3);      // RET 0xC
//
//   if (dword[this+0x24] == 0x80) return <caller's EAX>;          // `cmp dword ptr [esi+0x24],0x80; jz ret`: NO write to EAX at all (entry EAX comes back)
//   O24 = [this+8] + 0x24;  C1 = a2 + O24                          // x87: fld [a2+i]; fadd [O24+i], three components, stored as floats (`fxch st2` + 3 x fstp)
//   0x004BA7E0(this /*ECX*/, a1->0x10, a3, &C1, &L2, &L3, &L4);    // __thiscall, SIX stack args (RET 0x18); writes through the pointers, C1/L2/L3/L4 are 12-byte vectors (below)
//   O30 = [this+8] + 0x30  (re-read after the call);  M = O30 + L2                       // fld [O30+i]; fadd [L2+i]
//   N = copy of M (three raw dword moves);  O40 = [this+8] + 0x40  (re-read);  M = M - O40  (fld [M]; fsub [O40]);  O40 = [this+8] + 0x40 (re-read);  N = N + O40 (fld [N]; fadd [O40])
//   if (!(M.x < 0)) exit;  if (!(N.x > 0)) exit;  if (!(M.y < 0)) exit;  if (!(N.y > 0)) exit;  if (!(L2.z < a1->0xC)) exit;       // x87 fcomp + `test ah,5` (jp) / `test ah,0x41` (jnz): ordered strict compares
//   a1[0] = 0x00424310(engine = [[0x006A8C64] + 0x98], this);       // GeomPtrToRef (__thiscall, 1 stack arg: RET 4 after `mov ecx,[ecx+4]; jmp 0x4283E0`)
//   a1[1] = L2.x (raw);  a1[2] = L2.y (raw);  a1[3] = L2.z (raw);   return L2.z (raw dword);
//
// EAX AT THE RET (three cases, all reproduced): (1) the early `jz`: the caller's EAX unchanged (`entryEax`, the hook stub copies it into EDX for a 2nd parameter named so);
// (2) every `exit` after an x87 compare: EAX = (high half of a STACK address, left by `lea eax,[esp+0x14]` = &M at 0x4BAC28) | AX of the last `fnstsw ax`, i.e. the WHOLE status word
// (C0-C3, TOP = 0, and the sticky exception flags of every x87 operation executed since the last fnclex: IE/DE/ZE/OE/UE/PE) - reproduced by executing the very same x87 operations in the
// same order (also the ones whose results are unused) in __asm blocks; the stack-address half is the high half of the address of OUR local M (a stack address like the original's;
// carries no information); (3) the success path: `mov eax,[esp+0x30]` = the raw dword of L2.z, a full write after all calls.
// Callee-EAX audit: 0x00424310 -> 0x004283E0 / 0x00428370 write all of EAX (see ZCONTROL_vf082); its result is stored into a1[0] and then overwritten in EAX by the L2.z load. 0x004BA7E0 result unused.
// Global read: 0x006A8C64 (pointer, then +0x98 -> engine object), read AFTER the compares, only on the success path.
// R2: the original's locals are `sub esp,0x68` = 0x68 bytes; the pointers passed to 0x004BA7E0 sit at frame offsets +0x2C (C1), +0x20 (L2), +0x38 (L3), +0x44 (L4) (E-0x3C, E-0x48, E-0x30, E-0x24
// relative to the entry esp): this reimplementation keeps the same 0x68-byte frame with the same offsets, M at +0x08, N at +0x14, so a callee that writes beyond 12 bytes stays inside.
// NOT CHECKED BY THE LAB (assumptions): 0x004BA7E0 is mocked (it does x87 work and calls the engine; its status-word side effects on the real FPU are the same for both versions because both call it
// at the same point); the live FPU precision control (run at FNLAB_PC=24/53/64); the pre-call x87 history in the game (sticky flags enter EAX on the exit paths; same code runs, so same history);
// [this+8] and the objects are re-read after the callee exactly as in the original (the lab mock switches [this+8]).
// Verified in the function lab (tests/lab/ZWINOBJ_vf132.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// dst[i] = a[i] + b[i]   (fld [a+4i]; fadd [b+4i]; ...; fxch st2; fstp dst x3)
__declspec(noinline) void ZWINOBJ_vf132_Add(float* dst, const float* a, const float* b) {
    __asm {
        mov   ecx, dst
        mov   edx, a
        mov   eax, b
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
// dst[i] = a[i] - b[i]
__declspec(noinline) void ZWINOBJ_vf132_Sub(float* dst, const float* a, const float* b) {
    __asm {
        mov   ecx, dst
        mov   edx, a
        mov   eax, b
        fld   dword ptr [edx]
        fsub  dword ptr [eax]
        fld   dword ptr [edx + 4]
        fsub  dword ptr [eax + 4]
        fld   dword ptr [edx + 8]
        fsub  dword ptr [eax + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
}
// fld [p]; fcomp [q]; fnstsw ax  -> AX
__declspec(noinline) uint32_t ZWINOBJ_vf132_Cmp(const void* p, const void* q) {
    uint32_t sw;
    __asm {
        mov   edx, p
        mov   eax, q
        fld   dword ptr [edx]
        fcomp dword ptr [eax]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
inline bool parityEven(uint32_t v) { v &= 0xFFu; v ^= v >> 4; v ^= v >> 2; v ^= v >> 1; return (v & 1u) == 0; }   // PF after `test ah,mask`
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJ_vf132(void* self, uint32_t entryEax, void* a1, const float* a2, uint32_t a3) {
    if (h2::rd<uint32_t>(self, 0x24) == 0x80u) return entryEax;

    alignas(4) uint8_t frame[0x68];                       // the original's locals (E-0x68 .. E)
    float* const M  = reinterpret_cast<float*>(frame + 0x08);
    float* const N  = reinterpret_cast<float*>(frame + 0x14);
    float* const L2 = reinterpret_cast<float*>(frame + 0x20);
    float* const C1 = reinterpret_cast<float*>(frame + 0x2C);
    float* const L3 = reinterpret_cast<float*>(frame + 0x38);
    float* const L4 = reinterpret_cast<float*>(frame + 0x44);
    const uint32_t stackHi = A32(M) & 0xFFFF0000u;

    ZWINOBJ_vf132_Add(C1, a2, reinterpret_cast<const float*>(static_cast<const uint8_t*>(h2::rdp(self, 0x08)) + 0x24));
    h2::callThis<uint32_t>(0x004BA7E0, self, h2::rd<uint32_t>(a1, 0x10), a3, A32(C1), A32(L2), A32(L3), A32(L4));
    ZWINOBJ_vf132_Add(M, reinterpret_cast<const float*>(static_cast<const uint8_t*>(h2::rdp(self, 0x08)) + 0x30), L2);
    h2::wr<uint32_t>(N, 0, h2::rd<uint32_t>(M, 0));       // raw dword copies (integer moves)
    h2::wr<uint32_t>(N, 4, h2::rd<uint32_t>(M, 4));
    h2::wr<uint32_t>(N, 8, h2::rd<uint32_t>(M, 8));
    ZWINOBJ_vf132_Sub(M, M, reinterpret_cast<const float*>(static_cast<const uint8_t*>(h2::rdp(self, 0x08)) + 0x40));
    ZWINOBJ_vf132_Add(N, N, reinterpret_cast<const float*>(static_cast<const uint8_t*>(h2::rdp(self, 0x08)) + 0x40));

    const void* const zero = reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0));
    uint32_t sw = ZWINOBJ_vf132_Cmp(M + 0, zero);                       // M.x < 0 ?
    if (parityEven((sw >> 8) & 5u)) return stackHi | sw;
    sw = ZWINOBJ_vf132_Cmp(N + 0, zero);                                // N.x > 0 ?
    if (((sw >> 8) & 0x41u) != 0) return stackHi | sw;
    sw = ZWINOBJ_vf132_Cmp(M + 1, zero);                                // M.y < 0 ?
    if (parityEven((sw >> 8) & 5u)) return stackHi | sw;
    sw = ZWINOBJ_vf132_Cmp(N + 1, zero);                                // N.y > 0 ?
    if (((sw >> 8) & 0x41u) != 0) return stackHi | sw;
    sw = ZWINOBJ_vf132_Cmp(L2 + 2, static_cast<const uint8_t*>(a1) + 0xC);   // L2.z < a1->0xC ?
    if (parityEven((sw >> 8) & 5u)) return stackHi | sw;

    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t handle = h2::callThis<uint32_t>(0x00424310, engine, A32(self));
    const uint32_t zx = h2::rd<uint32_t>(L2, 0), zy = h2::rd<uint32_t>(L2, 4), zz = h2::rd<uint32_t>(L2, 8);
    h2::wr<uint32_t>(a1, 0x00, handle);
    h2::wr<uint32_t>(a1, 0x04, zx);
    h2::wr<uint32_t>(a1, 0x08, zy);
    h2::wr<uint32_t>(a1, 0x0C, zz);
    return zz;
}

} // namespace h2::impl
