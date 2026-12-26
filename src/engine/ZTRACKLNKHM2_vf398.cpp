// ZTRACKLNKHM2 vtable slot 398 ("ShotDamageCaller") -- 0x0050B340 -- resolve the three object references of a shot record a1, build the shooter-to-target vector and a hit record on the
// stack, tell `this` about it through five virtual calls and finally send the hit with this.vf399().
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf398(ZTRACKLNKHM2* this, ZShotRec* a1);        // RET 4; EAX = 0 when a reference does not resolve, else the result of this.vf399()
//
//   eng = [[0x006A8C64] + 0x98]  (re-read from the global for EVERY call below);   GeomRefToPtr = 0x00424330 (__thiscall on eng, ONE stack arg, RET 4)
//   obj1 = GeomRefToPtr(a1->0xC);  if (!obj1) return 0;                    // EAX = EBX = 0 at the `jz`; callee 0x424330 -> 0x428470 writes all of EAX (audit: not leaky)
//   r2   = GeomRefToPtr(a1->0x8);        frame[S+0x5C] = r2;               // stored in the frame (re-read later)
//   edi  = GeomRefToPtr(a1->0x10);       if (!edi) return 0;
//   frame[S+0x60] = edi.vf196();         // vtable +0x310, NO stack args; the result is stored and later compared: EAX AT THE CALL = [edi] (the vtable pointer): naked thunk
//   A = {0,0,0};  this.vf34(&A);         // +0x88 (1 stack arg; result unused);   B = {0,0,0};  obj1.vf34(&B);
//   A = A - B  (x87: fld [A+i]; fsub [B+i], fxch st2, 3 x fstp)
//   len = sqrt((A.z*A.z + A.y*A.y) + A.x*A.x) stored as float at frame[S+0x2C]   (x87, extended precision until the fstp)
//   hit record R at frame[S+0x28]: {+0x00 dword = 1, +0x04 float len, +0x08.. = P0[0x28], P0[0x2C], P0[0x30], P0[0x0C], P0[0x10], P0[0x14] (6 dwords, P0 = [a1] read ONCE here),
//                                  +0x20 byte 0, +0x21 float 1.0 (unaligned), +0x25/+0x29/+0x2D dwords 0}     // S+0x28/0x2C/0x30..0x44, S+0x48/0x49/0x4D/0x51/0x55
//   hit result record V1 = H at frame[S+0x6C .. S+0xA0) (0x34 bytes, passed by address to vf36 / vf400 / vf401 / vf399; vf399 puts it into the HM2_ProjectileHit message):
//     H+0x00 = P0[0x28], P0[0x2C], P0[0x30];  H+0x0C (= V2) = P0[0x0C], P0[0x10], P0[0x14]  (copied from the same P0);  H+0x1C = a1->0xC (shooter ref, RE-READ at 0x0050B4C1,
//     stored 0x0050B4C4, between the R copy and the H copy);  H+0x2C = 1 (0x0050B4FE, right before the vf36 call);  vf400 writes H+0x18 / +0x24 / +0x30 (and on some paths
//     H+0x0C..+0x14, H+0x2C = 1), vf401 writes H+0x20 / +0x28;  H+0x24 is overwritten with o.vf196() (the ammo type) after vf401 (0x0050B5B5).  vf399 reads H+0x24 (force table
//     index, 0x0050BEDA) and H+0x2C (== 2: force 20, 0x0050BF27). Before 2026-12-26 H+0x1C / +0x24 / +0x2C were taken for dead slots and not stored: every bullet's ragdoll push was 0.
//   this.vf36(&V1);  this.vf37(&V2);                                                             // +0x90 / +0x94, 1 stack arg each, results unused
//   if (frame[S+0x60] != 8 && frame[S+0x60] != 9) frame[S+0x49] = (float) edi.vf207(frame[S+0x5C], frame[S+0x2C] /*raw dword of len*/);   // +0x33C, 2 stack args, result in ST0 -> fstp
//   this.vf400(&V1, &R);  this.vf401(&V1, &R, edi);                                              // +0x640 / +0x644 (RET 8 / RET 12), results unused
//   V1 = P0'[0x28], [0x2C], [0x30], [0x0C], [0x10], [0x14]  with P0' = [a1] RE-READ after the calls (frame[S+0x6C..0x80])
//   o = edi.vf200(0);                    // +0x320, ONE stack arg (EBX = 0): EAX AT THE CALL = P0'[0x14] (the last dword loaded): naked thunk; the result is dereferenced (an object)
//   H+0x24 = o.vf196();                  // +0x310, no stack args, EAX AT THE CALL = o (`mov edx,[eax]; mov ecx,eax`): naked thunk; result stored to [S+0x90] = H+0x24 (the ammo type)
//   return this.vf399(&V1);              // +0x63C, 1 stack arg; EAX AT THE CALL = [this] (the vtable pointer): naked thunk; its EAX is the result of this function
//
// EAX AT THE RET: 0 (both early exits) or the full EAX of this.vf399. The slot-399 target of the ZTRACKLNKHM2 hierarchy is 0x0050BE80 (writes EAX, not leaky per tools/audit_callee_eax), but
// descendants are not excluded, so the call keeps the original's EAX = vtable pointer (preload thunk) and the lab mock passes the entry EAX through half of the time.
// Virtual calls through a loaded pointer (edi, o): slot 196/200 targets differ per class (some leak EAX, some take other argument counts); the original's EAX at each call is reproduced by
// preload thunks (vf196 first call: EAX = vtable of edi; vf200: EAX = P0'[0x14]; second vf196: EAX = o); the second vf196 result is H+0x24, read by vf399.
// R2 / frame: the original has `sub esp,0x68`+... = 0x90 bytes of locals (S+0x10 .. S+0xA0, S = esp after the prologue pushes). This reimplementation keeps ONE 0x90-byte frame with the SAME
// offsets (frame index = S-offset - 0x10) and reads every slot back from it exactly where the original does (saved r2/r310, len, ...), so a callee that scribbles over the frame behind one of the
// pointers it was given changes both versions alike. The only dead slots of the original are the compiler's pointer spills [S+0x64]/[S+0x68] (not stored). [S+0x88], [S+0x90], [S+0x98]
// are NOT dead: they are H+0x1C / +0x24 / +0x2C of the record whose address goes to vf36 / vf400 / vf401 / vf399 (stored exactly where the original stores them).
// NOT CHECKED BY THE LAB (assumptions): the real classes of `edi` (a hit object) and of the callees' stack-argument counts: the call sites push the same number of arguments as the original
// and each callee is assumed to pop them (as in the original); vf207's x87 return value is stored with `fstp` straight after the call (like the original; a callee that returns with an empty FP
// stack would behave the same way in both); the frame addresses seen by the callee differ from the original's by the usual stack offset.
// Globals read: 0x006A8C64 (pointer, three reads). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf398.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x310]     (edi.vf196(): EAX at the call = the vtable pointer, no stack args)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf398_V196a(void* obj) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x310]
        ret  4
    }
}
// mov edx,[eax] ; mov ecx,eax ; call [edx+0x310]   (o.vf196(): EAX at the call = o itself, no stack args)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf398_V196b(void* obj) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        mov  ecx, eax
        call dword ptr [edx + 0x310]
        ret  4
    }
}
// mov edx,[ecx] ; push arg ; call [edx+0x320] with EAX = eaxIn    (edi.vf200(0): one stack argument)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf398_V200(void* obj, uint32_t eaxIn, uint32_t arg) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x320]
        ret  12
    }
}
// mov eax,[ecx] ; push argp ; call [eax+0x63C]   (this.vf399(&V1): EAX at the call = the vtable pointer)
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf398_V399(void* self, void* argp) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x63C]
        ret  8
    }
}
// edi.vf207(a0, a1): two stack arguments (a0 pushed last = first argument), float result in ST0 stored with fstp into *dest right after the call
__declspec(naked) void __stdcall ZTRACKLNKHM2_vf398_V207(void* obj, uint32_t a0, uint32_t a1, void* dest) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push dword ptr [esp + 12]       // a1
        push dword ptr [esp + 12]       // a0 (shifted by the first push)
        call dword ptr [edx + 0x33C]
        mov  eax, [esp + 16]
        fstp dword ptr [eax]
        ret  16
    }
}
// A = A - B (fld [A+4i]; fsub [B+4i]; ...; fxch st2; 3 x fstp [A+4i])
__declspec(noinline) void ZTRACKLNKHM2_vf398_Sub(float* A, const float* B) {
    __asm {
        mov   ecx, A
        mov   edx, B
        fld   dword ptr [ecx]
        fsub  dword ptr [edx]
        fld   dword ptr [ecx + 4]
        fsub  dword ptr [edx + 4]
        fld   dword ptr [ecx + 8]
        fsub  dword ptr [edx + 8]
        fxch  st(2)
        fstp  dword ptr [ecx]
        fstp  dword ptr [ecx + 4]
        fstp  dword ptr [ecx + 8]
    }
}
// *dst = sqrt((A.z*A.z + A.y*A.y) + A.x*A.x)  (float store)
__declspec(noinline) void ZTRACKLNKHM2_vf398_Len(const float* A, float* dst) {
    __asm {
        mov   ecx, A
        mov   edx, dst
        fld   dword ptr [ecx + 8]
        fmul  dword ptr [ecx + 8]
        fld   dword ptr [ecx + 4]
        fmul  dword ptr [ecx + 4]
        faddp st(1), st(0)
        fld   dword ptr [ecx]
        fmul  dword ptr [ecx]
        faddp st(1), st(0)
        fsqrt
        fstp  dword ptr [edx]
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf398(void* self, void* /*edx*/, void* a1) {
    alignas(4) uint8_t frame[0x90];                       // S+0x10 .. S+0xA0
    uint8_t* const S = frame - 0x10;                      // S-relative addressing as in the original (only [S+0x10 .. S+0xA0) is touched)
    auto at = [&](uintptr_t soff) { return S + soff; };

    const uint32_t ref1 = h2::rd<uint32_t>(a1, 0x0C);
    const uint32_t obj1 = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref1);
    if (obj1 == 0) return 0u;

    const uint32_t ref2 = h2::rd<uint32_t>(a1, 0x08);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref2);
    const uint32_t ref3 = h2::rd<uint32_t>(a1, 0x10);
    h2::wr<uint32_t>(at(0x5C), 0, r2);
    void* const engine3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const edi = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, engine3, ref3)));
    if (edi == nullptr) return 0u;

    h2::wr<uint32_t>(at(0x60), 0, ZTRACKLNKHM2_vf398_V196a(edi));

    for (int i = 0; i < 3; ++i) h2::wr<uint32_t>(at(0x10), 4 * i, 0u);            // A = 0
    h2::vcall<uint32_t>(self, 34, A32(at(0x10)));
    for (int i = 0; i < 3; ++i) h2::wr<uint32_t>(at(0x1C), 4 * i, 0u);            // B = 0
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(obj1)), 34, A32(at(0x1C)));

    float* const A = reinterpret_cast<float*>(at(0x10));
    ZTRACKLNKHM2_vf398_Sub(A, reinterpret_cast<const float*>(at(0x1C)));
    const void* const P0 = h2::rdp(a1, 0x00);                                     // `mov eax,[ebp]`: read once for both copies below
    ZTRACKLNKHM2_vf398_Len(A, reinterpret_cast<float*>(at(0x2C)));
    h2::wr<uint32_t>(at(0x28), 0, 1u);                                            // `mov [esp+0x28],ecx` (ecx = 1)
    for (int i = 0; i < 6; ++i) h2::wr<uint32_t>(at(0x30), 4 * i, 0u);            // zero stores S+0x30..0x44
    h2::wr<uint32_t>(at(0x4D), 0, 0u);
    h2::wr<uint32_t>(at(0x51), 0, 0u);
    h2::wr<uint32_t>(at(0x55), 0, 0u);
    h2::wr<uint32_t>(at(0x49), 0, 0x3F800000u);
    h2::wr<uint8_t>(at(0x48), 0, 0u);
    h2::wr<uint32_t>(at(0x30), 0, h2::rd<uint32_t>(P0, 0x28));
    h2::wr<uint32_t>(at(0x34), 0, h2::rd<uint32_t>(P0, 0x2C));
    h2::wr<uint32_t>(at(0x38), 0, h2::rd<uint32_t>(P0, 0x30));
    h2::wr<uint32_t>(at(0x3C), 0, h2::rd<uint32_t>(P0, 0x0C));
    h2::wr<uint32_t>(at(0x40), 0, h2::rd<uint32_t>(P0, 0x10));
    h2::wr<uint32_t>(at(0x44), 0, h2::rd<uint32_t>(P0, 0x14));
    h2::wr<uint32_t>(at(0x88), 0, h2::rd<uint32_t>(a1, 0x0C));                      // H+0x1C = shooter ref (0x0050B4C1 re-reads [a1+0xC]; 0x0050B4C4)
    h2::wr<uint32_t>(at(0x6C), 0, h2::rd<uint32_t>(P0, 0x28));
    h2::wr<uint32_t>(at(0x70), 0, h2::rd<uint32_t>(P0, 0x2C));
    h2::wr<uint32_t>(at(0x74), 0, h2::rd<uint32_t>(P0, 0x30));
    h2::wr<uint32_t>(at(0x78), 0, h2::rd<uint32_t>(P0, 0x0C));
    h2::wr<uint32_t>(at(0x7C), 0, h2::rd<uint32_t>(P0, 0x10));
    h2::wr<uint32_t>(at(0x80), 0, h2::rd<uint32_t>(P0, 0x14));
    h2::wr<uint32_t>(at(0x98), 0, 1u);                                            // H+0x2C = 1 (0x0050B4FE)

    h2::vcall<uint32_t>(self, 36, A32(at(0x6C)));
    h2::vcall<uint32_t>(self, 37, A32(at(0x78)));

    const uint32_t kind = h2::rd<uint32_t>(at(0x60), 0);
    if (kind != 8u && kind != 9u) {
        const uint32_t lenRaw = h2::rd<uint32_t>(at(0x2C), 0);
        const uint32_t obj2 = h2::rd<uint32_t>(at(0x5C), 0);
        ZTRACKLNKHM2_vf398_V207(edi, obj2, lenRaw, at(0x49));
    }
    h2::vcall<uint32_t>(self, 400, A32(at(0x6C)), A32(at(0x28)));
    h2::vcall<uint32_t>(self, 401, A32(at(0x6C)), A32(at(0x28)), A32(edi));

    const void* const P1 = h2::rdp(a1, 0x00);                                     // re-read after the calls
    h2::wr<uint32_t>(at(0x6C), 0, h2::rd<uint32_t>(P1, 0x28));
    h2::wr<uint32_t>(at(0x70), 0, h2::rd<uint32_t>(P1, 0x2C));
    h2::wr<uint32_t>(at(0x74), 0, h2::rd<uint32_t>(P1, 0x30));
    h2::wr<uint32_t>(at(0x78), 0, h2::rd<uint32_t>(P1, 0x0C));
    h2::wr<uint32_t>(at(0x7C), 0, h2::rd<uint32_t>(P1, 0x10));
    const uint32_t last14 = h2::rd<uint32_t>(P1, 0x14);
    h2::wr<uint32_t>(at(0x80), 0, last14);

    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(ZTRACKLNKHM2_vf398_V200(edi, last14, 0u)));
    h2::wr<uint32_t>(at(0x90), 0, ZTRACKLNKHM2_vf398_V196b(o));                  // H+0x24 = ammo type (0x0050B5B5), after vf400 wrote its own H+0x24
    return ZTRACKLNKHM2_vf398_V399(self, at(0x6C));
}

} // namespace h2::impl
