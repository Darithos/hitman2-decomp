// ConstrainedParticleSystem::CheckCollision3 -- 0x004E19B0 -- (x87) collide the system's first edge (particles 0 and 1 of the position array) against every collision triangle the
// world's collision list returns (two passes, the line-between-particles test 0x004E1620 in between when this->0x50 is set).
//
//   uint32_t __thiscall CheckCollision3(ConstrainedParticleSystem* this);         // plain RET; EAX: see below (the original ends `xor al,al`, bits 8..31 are defined)
//
// One pass (run twice; everything re-read for the second pass):
//   P0 = this->0x0F (unaligned) + 0x104;  P1 = P0 + 0xC;  P2 = P0 + 0x24;  hit = 0;
//   list = this->0x5D->0x14;  if (list == 0) goto next;                           // EAX = P0 at this exit
//   list->vf18(&it);  item = list(re-read)->vf21(&it);  if (item == 0) goto next; // `call [edx+0x48]` / `call [edx+0x54]`, one stack argument each (the iterator state)
//   do {
//     D = P1 - P0;                                                                // x87 FSUB, FSTP float
//     if (0x004E0D80(ECX = &V, EDX = P0, &D, item + 0x34, item + 0x10, &t, 0) & 0xFF   // custom register convention (ECX, EDX + 5 stack args, RET 0x14), AL = hit
//         && t >= 0.0f && t <= 1.0f) {                                           // FCOMP 0.0f `test ah,1; jnz`, FCOMP 1.0f `test ah,0x41; jp` (NaN: no)
//       P1 = V (raw dwords);
//       0x004E1160(this, &out1, P1, &out2, P2, item + 4, 15.0f);                 // RET 0x18 (6 stack args; ECX = this but never read by the callee)
//       P1 = out1;  P2 = out2;  hit = 1;
//     }
//     item = list(re-read)->vf21(&it);
//   } while (item != 0);
//   if (hit) { P1 = P1; P2 = P2; }                                                // the original copies both vectors onto themselves (dword loads + stores): reproduced
// next:  after pass 1: if (this->0x50 (byte)) 0x004E1620(this);                   // CollideLineBetweenParticles3, __thiscall, plain RET, result unused
//
// EAX AT THE RET (`xor al,al` on the last value of EAX): pass 2 ended at `list == 0` -> P0 & ~0xFF; the first vf21 returned 0 or the loop ended without a hit -> 0
// (vf21's full EAX = 0 was tested with `test eax,eax`, then `mov al,hit` = 0); the loop ended with a hit -> (dword at P2 + 4 & ~0xFF) (the last self copy loads it into EAX).
// Frame (R2): fr[] has the original's 0x68-byte local layout (index k = the original's [esp + 0x10 + 4k] after its four pushes): t at 0x18, V 0x30, out1 0x3C, out2 0x48, D 0x54,
// the iterator state at 0x60 (pass 1) / 0x6C (pass 2), so every buffer handed to a callee has the same room as in the original.
// vf21 is called with EAX = &it like the original (`lea eax,[esp+0x60]; push eax`): a callee that returned without writing EAX would hand that back (ConstrainedParticleSystem_CheckCollision3_CallEax1).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_CheckCollision3.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;
using h2::wr;

namespace {
inline uint32_t u32p(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   (a __thiscall method with one stack argument, RET 4, that may return without writing EAX)
__declspec(naked) uint32_t __stdcall ConstrainedParticleSystem_CheckCollision3_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// ECX = ecxv, EDX = edxv, five stack arguments (a1 pushed last), callee pops them (RET 0x14)
__declspec(naked) uint32_t __stdcall ConstrainedParticleSystem_CheckCollision3_CallFast5(uintptr_t fn, uint32_t ecxv, uint32_t edxv, uint32_t a1, uint32_t a2, uint32_t a3,
                                                                                       uint32_t a4, uint32_t a5) {
    __asm {
        push dword ptr [esp + 32]       // a5
        push dword ptr [esp + 32]       // a4
        push dword ptr [esp + 32]       // a3
        push dword ptr [esp + 32]       // a2
        push dword ptr [esp + 32]       // a1
        mov  eax, [esp + 24]            // fn
        mov  ecx, [esp + 28]
        mov  edx, [esp + 32]
        call eax
        ret  32
    }
}
// dst = a - b (three floats; FLD/FSUB x3, FXCH ST2, FSTP x3 as in the original)
__declspec(noinline) void ConstrainedParticleSystem_CheckCollision3_Sub(float* dst, const float* a, const float* b) {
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

// One pass. `it` = the iterator state slot (fr[20] or fr[23]). Returns the EAX the original has at the end of the pass.
uint32_t ConstrainedParticleSystem_CheckCollision3_Pass(void* self, uint32_t* fr, uint32_t* it) {
    uint8_t* const p0 = static_cast<uint8_t*>(rdp(self, 0x0F)) + 0x104;
    uint32_t* const P1 = reinterpret_cast<uint32_t*>(p0 + 0xC);
    uint32_t* const P2 = reinterpret_cast<uint32_t*>(p0 + 0x24);
    bool hit = false;
    void* list = rdp(rdp(self, 0x5D), 0x14);
    if (list == nullptr) return u32p(p0);
    h2::vcall<void>(list, 18, it);
    list = rdp(rdp(self, 0x5D), 0x14);
    uint32_t item = ConstrainedParticleSystem_CheckCollision3_CallEax1(rd<uint32_t>(rdp(list, 0), 0x54), u32p(list), u32p(it), u32p(it));
    if (item == 0u) return 0u;
    float* const t = reinterpret_cast<float*>(&fr[2]);
    uint32_t* const V = &fr[8];
    uint32_t* const out1 = &fr[11];
    uint32_t* const out2 = &fr[14];
    float* const D = reinterpret_cast<float*>(&fr[17]);
    const uintptr_t fn0D80 = h2::resolveCall(0x004E0D80);
    do {
        ConstrainedParticleSystem_CheckCollision3_Sub(D, reinterpret_cast<const float*>(P1), reinterpret_cast<const float*>(p0));
        const uint32_t r = ConstrainedParticleSystem_CheckCollision3_CallFast5(fn0D80, u32p(V), u32p(p0), u32p(D), item + 0x34u, item + 0x10u, u32p(t), 0u);
        if ((r & 0xFFu) != 0u && *t >= 0.0f && *t <= 1.0f) {
            P1[0] = V[0];
            P1[1] = V[1];
            P1[2] = V[2];
            h2::callThis<uint32_t>(0x004E1160, self, out1, P1, out2, P2, item + 4u, 0x41700000u);
            P1[0] = out1[0];
            P1[1] = out1[1];
            P1[2] = out1[2];
            P2[0] = out2[0];
            P2[1] = out2[1];
            P2[2] = out2[2];
            hit = true;
        }
        list = rdp(rdp(self, 0x5D), 0x14);
        item = ConstrainedParticleSystem_CheckCollision3_CallEax1(rd<uint32_t>(rdp(list, 0), 0x54), u32p(list), u32p(it), u32p(it));
    } while (item != 0u);
    if (!hit) return 0u;
    volatile uint32_t* const q1 = P1;                // the original's self copies (`mov ecx,[esi]; mov [eax],ecx` with eax = esi, ...)
    volatile uint32_t* const q2 = P2;
    q1[0] = q1[0];
    q1[1] = q1[1];
    q1[2] = q1[2];
    q2[0] = q2[0];
    const uint32_t last = q2[1];
    q2[1] = last;
    q2[2] = q2[2];
    return last;
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_CheckCollision3(void* self, void* /*edx*/) {
    uint32_t fr[26];                                 // the original's 0x68 bytes of locals ([esp+0x10 .. esp+0x78) after its pushes)
    ConstrainedParticleSystem_CheckCollision3_Pass(self, fr, &fr[20]);
    if (rd<uint8_t>(self, 0x50) != 0u) h2::callThis<uint32_t>(0x004E1620, self);
    const uint32_t eax = ConstrainedParticleSystem_CheckCollision3_Pass(self, fr, &fr[23]);
    return eax & 0xFFFFFF00u;
}

} // namespace h2::impl
