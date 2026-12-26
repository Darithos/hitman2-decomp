// ZSNDOBJ vtable slot 110 -- 0x00454A30 -- load the sound parameters of this->0x18 (the sound descriptor) from a record stream.
//
//   uint32_t __thiscall ZSNDOBJ_vf110(ZSNDOBJ* this, ZStream* stream);        // RET 4; EAX = the result of the final stream->SkipRecord() (0x005BF900), see below
//
//   0x0047E340(this, stream);                                                 // base load: `ret 4` stub, result dead
//   sys = [g_pSysInterface (0x006A8C64)];  if (sys[0x189C] == 0) goto END[EAX = sys];
//   if (IsLoading(sys[0x98]) /*0x0041CBC0: mov al,[ecx+0xBAA]; ret*/) goto END[EAX = IsLoading's EAX];   // AL only
//   d = this[0x18];  if (d == 0) goto END[EAX = 0];
//   stream->Read(&v0, 1)           0x005C0460, __thiscall RET 8
//   switch (v0) { case 0..3: this[0x18][8] = v0 + 1; default (unsigned > 3): h = [0x006A8C88]; if (h) h(); else INT3 /*resumes*/; }
//   stream->Read(this[0x18] + 0x70, 1);  stream->ReadF(this[0x18] + 0x40, 1) ... +0x44, +0x48, +0x4C   (0x005C0150, RET 8; this[0x18] is RE-READ before every call)
//   if ((uint8)stream->Peek() /*0x005BF8E0*/ == 3) stream->Read(&A, 1) via the thunk 0x005C0240 (`jmp 0x005C0460`);
//   t = stream->Peek();  if ((uint8)t != 3) goto END[EAX = t];                // t is the full EAX of 0x005BF8E0 (a full writer)
//   A = 0;  stream->Read(&A, 1);  if (A) this[0x18][0x3C] |= 8;               // `or dword [eax+0x3c],8`
//   stream->ReadF(this[0x18] + 0x7C, 1);  stream->ReadF(&v1, 1);
//   c = this[0x18];                                                           // read ONCE for the float block
//   if (c[0x7C] == 0.0f /*FCOMP [0x0063B7F0] with the FPU status word: only the equal case falls through, NaN / ordered != take the JP*/) { c[0x50] = 1.0f; c[0x54] = 2.0f; }
//   else { ST0 = v1 * [0x00641A60]; c[0x50] = (float)ST0; c[0x54] = (float)(ST0 * c[0x7C] * [0x00641A5C]); }      // FLD / FMUL / FST / FMUL / FMUL / FSTP in one __asm block
//   stream->Read(&v2, 1);  this[0x18][0x28] = v2;
//   stream->Read(&A, 1);  d = this[0x18];  e = d[0x3C];  if (A) { e |= 2; d[0x3C] = e; } else { e &= ~2; d[0x3C] = e; }  goto END[EAX = e];
//   END: return stream->SkipRecord() /*0x005BF900*/ with the EAX of the path above.
//
// EAX AT THE RET (R1 / callee-EAX): the result of 0x005BF900, which is a KNOWN PARTIAL-EAX callee (it returns after `mov al,[edx]` on a 0xFF record, leaving the caller's EAX in bits 8..31),
// and the original reaches it with a path-dependent EAX (the values listed at END above). The call therefore goes through a naked thunk that loads ECX = stream and EAX = that value.
// The same for IsLoading (0x0041CBC0, AL only): EAX = sys at its call (thunk). 0x005BF8E0, 0x005C0460 / 0x005C0150 / 0x005C0240 are full writers (tools/audit_callee_eax.py), their results
// are used plainly (0x005BF8E0's full EAX flows to END on the second-peek path) or dead.
// Locals (R2): v0 / v1 / v2 are three dwords of the original's `sub esp,0xC` frame (4 bytes of room each: the third ends at the return address); the scratch dword A is the original's own
// incoming ARGUMENT SLOT ([esp+0x18] = the stream argument, overwritten by the reads after `edi` was loaded): here a local dword. The mocks write 4 bytes into each.
// The INT3 / handler (default of the switch) is the original's own assert hook: INT3 resumes after the breakpoint is handled; the handler is called with EAX = h and ECX/EDX whatever
// the original had (unknown to the hook: not reproduced). x87: FCOMP + FNSTSW + `test ah,0x44; jp` and the float block are executed as the original's own instruction sequence (live precision control).
// Unchecked by the lab: the real stream class (all callees mocked), IsLoading's real byte, ECX/EDX at the handler call.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- __thiscall callee without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSNDOBJ_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov eax,h ; call eax ; ret
__declspec(naked) void __stdcall ZSNDOBJ_vf110_CallHandler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
// FLD [c+0x7C]; FCOMP [0x0063B7F0]; FNSTSW AX; TEST AH,0x44; (JP taken -> 1)  => returns 1 when the original takes the JP branch (the scaling path), 0 for the "equal" path
uint32_t __stdcall ZSNDOBJ_vf110_CmpJp(const void* c) {
    uint32_t r;
    __asm {
        mov  ecx, c
        fld  dword ptr [ecx + 0x7c]
        fcomp dword ptr ds:[0x0063B7F0]
        fnstsw ax
        test ah, 0x44
        setp al
        movzx eax, al
        mov  r, eax
    }
    return r;
}
// FLD [v1]; FMUL [0x00641A60]; FST [c+0x50]; FMUL [c+0x7C]; FMUL [0x00641A5C]; FSTP [c+0x54]
void __stdcall ZSNDOBJ_vf110_Scale(const void* v1, void* c) {
    __asm {
        mov  eax, v1
        mov  ecx, c
        fld  dword ptr [eax]
        fmul dword ptr ds:[0x00641A60]
        fst  dword ptr [ecx + 0x50]
        fmul dword ptr [ecx + 0x7c]
        fmul dword ptr ds:[0x00641A5C]
        fstp dword ptr [ecx + 0x54]
    }
}
} // namespace

uint32_t __fastcall ZSNDOBJ_vf110(void* self, void* /*edx*/, void* stream) {
    uint32_t v0 = 0, v1 = 0, v2 = 0, a = 0;
    uint32_t eaxEnd = 0;
    bool toEnd = false;
    h2::callThis<uint32_t>(0x0047E340, self, stream);
    void* const sys = h2::gp(0x006A8C64);
    if (rd<uint32_t>(sys, 0x189C) == 0u) {
        eaxEnd = bits(sys);
        toEnd = true;
    } else {
        void* const engine = rdp(sys, 0x98);
        const uint32_t r = ZSNDOBJ_vf110_CallEax0(h2::resolveCall(0x0041CBC0), bits(engine), bits(sys));
        if ((r & 0xFFu) != 0u) {
            eaxEnd = r;
            toEnd = true;
        } else if (rd<uint32_t>(self, 0x18) == 0u) {
            eaxEnd = 0u;
            toEnd = true;
        }
    }
    if (!toEnd) {
        h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&v0), 1u);
        switch (v0) {
            case 0: wr<uint32_t>(rdp(self, 0x18), 8, 1u); break;
            case 1: wr<uint32_t>(rdp(self, 0x18), 8, 2u); break;
            case 2: wr<uint32_t>(rdp(self, 0x18), 8, 3u); break;
            case 3: wr<uint32_t>(rdp(self, 0x18), 8, 4u); break;
            default: {
                const uint32_t hnd = h2::g<uint32_t>(0x006A8C88);
                if (hnd != 0u) ZSNDOBJ_vf110_CallHandler(hnd);
                else __debugbreak();
                break;
            }
        }
        h2::callThis<uint32_t>(0x005C0460, stream, bits(rdp(self, 0x18)) + 0x70u, 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, bits(rdp(self, 0x18)) + 0x40u, 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, bits(rdp(self, 0x18)) + 0x44u, 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, bits(rdp(self, 0x18)) + 0x48u, 1u);
        h2::callThis<uint32_t>(0x005C0150, stream, bits(rdp(self, 0x18)) + 0x4Cu, 1u);
        if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 3u) h2::callThis<uint32_t>(0x005C0240, stream, static_cast<void*>(&a), 1u);
        const uint32_t t = h2::callThis<uint32_t>(0x005BF8E0, stream);
        if ((t & 0xFFu) != 3u) {
            eaxEnd = t;
        } else {
            a = 0;
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&a), 1u);
            if (a != 0u) {
                void* const d0 = rdp(self, 0x18);
                wr<uint32_t>(d0, 0x3C, rd<uint32_t>(d0, 0x3C) | 8u);
            }
            h2::callThis<uint32_t>(0x005C0150, stream, bits(rdp(self, 0x18)) + 0x7Cu, 1u);
            h2::callThis<uint32_t>(0x005C0150, stream, static_cast<void*>(&v1), 1u);
            void* const c = rdp(self, 0x18);
            if (ZSNDOBJ_vf110_CmpJp(c) == 0u) {
                wr<uint32_t>(c, 0x50, 0x3F800000u);
                wr<uint32_t>(c, 0x54, 0x40000000u);
            } else {
                ZSNDOBJ_vf110_Scale(&v1, c);
            }
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&v2), 1u);
            wr<uint32_t>(rdp(self, 0x18), 0x28, v2);
            h2::callThis<uint32_t>(0x005C0460, stream, static_cast<void*>(&a), 1u);
            void* const d = rdp(self, 0x18);
            uint32_t e = rd<uint32_t>(d, 0x3C);
            if (a != 0u) e |= 2u;
            else e &= 0xFFFFFFFDu;
            wr<uint32_t>(d, 0x3C, e);
            eaxEnd = e;
        }
    }
    return ZSNDOBJ_vf110_CallEax0(h2::resolveCall(0x005BF900), bits(stream), eaxEnd);
}

} // namespace h2::impl
