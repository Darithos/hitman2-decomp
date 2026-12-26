// ZTRACKLNKHM2 vtable slot 110 -- 0x00509880 -- load the track link's name copy and two geometry references from a record stream; report geometry objects that are not ready.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf110(ZTRACKLNKHM2* this, ZStream* stream);       // RET 4; EAX = the result of the final stream->SkipRecord() (0x005BF900), see below
//
//   0x00463C00(this, stream);                                              // base load: __thiscall RET 4, result dead
//   this[0x746] = 0;  this[0x74A] = 0;                                     // dwords (the original keeps EBX = this+0x746, EBP = this+0x74A)
//   len = strlen(this[0x58]) + 1;                                          // `or ecx,-1; xor eax,eax; repne scasb; not ecx` on the pointer read BEFORE the two stores
//   p = 0x004DFA10(len);  this[0x752] = p;                                 // __cdecl allocator (plain ret, `add esp,4`); this[0x58] is RE-READ after the call (the copy source)
//   strcpy(p, this[0x58])                                                  // forward byte loop `mov dl,[ecx]; inc ecx; mov [eax],dl; inc eax; test dl,dl; jnz`
//   if ((uint8)0x005BF8E0(stream) == 8) 0x005C0240(stream, &this[0x746], 1);       // peek record type (full-EAX writer), thunk of 0x005C0460 (read one dword); the same for &this[0x74A]
//   for each of the two handles h in {this[0x746], this[0x74A]} (read at the time, after the two reads above):
//       g = 0x00424330([[g_pSysInterface]+0x98], h);                       // GeomRefToPtr, __thiscall RET 4; the global is RE-READ for the second one
//       if (g != 0 && ((uint8)g->vf115(0x100001) == 0)) {                  // slot 115 (+0x1CC), 1 stack arg, only AL tested
//           o = this->vf113(&S1, 1);                                       // slot 113 (+0x1C4), 2 stack args (&S1, 1); S1 is the original's local string object
//           0x005B3060(o /*ECX*/);  0x005B28D0(&S1 /*ECX*/);               // `mov eax,[ecx]; ret` / string destructor
//       }
//   if ((g1 == 0) != (g2 == 0)) { this->vf113(&S2, 1);  0x005B28D0(&S2); }      // exactly one geometry missing
//   return stream->SkipRecord()  (0x005BF900) with the path's EAX:
//
// EAX AT THE RET (R1 / callee-EAX): 0x005BF900 is a known PARTIAL-EAX callee, and the original calls it with whatever EAX the code before it left: the last result of
//   (second block)  g2 == 0 -> 0 (the allocator-style `mov edi,eax; test edi` leaves EAX = g2 = 0);  AL != 0 -> the vf115 result;  AL == 0 -> the result of 0x005B28D0 (S1 destructor);
//   then, only when exactly one geometry is missing, the result of the S2 destructor 0x005B28D0 instead.
// So the final call goes through a naked thunk that loads ECX = stream and EAX = that value. Audit (tools/audit_callee_eax.py): 0x00424330, vf113 (0x0043C550), vf115 (0x0043E880), 0x005B3060,
// 0x005B28D0, 0x005BF8E0, 0x00463C00 are full writers on every path; their plain results are used for the tracking above.
// Locals (R2): the original's `sub esp,0x100` below the SEH record: S1 has 0x80 bytes of room (esp+0x10 .. esp+0x90), S2 the next 0x80 (esp+0x90 .. the SEH record); both are 0x80 here and the
// lab mocks fill the whole room. The EH frame (`push -1; push 0x634006; fs:[0]`, trylevel 0/1/-1 around the string objects) is not observable and not emulated.
// Page 0: a NULL result of the allocator would fault in the strcpy of the original too (not driven). Unchecked by the lab: the real string class / vf113 behaviour (mocked).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf110.cpp). Not hooked into the game.
#include <cstdint>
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
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf110(void* self, void* /*edx*/, void* stream) {
    uint8_t s1[0x80];
    uint8_t s2[0x80];
    h2::callThis<uint32_t>(0x00463C00, self, stream);
    const volatile uint8_t* src0 = static_cast<const volatile uint8_t*>(rdp(self, 0x58));
    wr<uint32_t>(self, 0x746, 0u);
    wr<uint32_t>(self, 0x74A, 0u);
    uint32_t len = 0;
    while (*src0++ != 0) ++len;
    ++len;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, len);
    {
        const volatile uint8_t* src = static_cast<const volatile uint8_t*>(rdp(self, 0x58));
        wr<uint32_t>(self, 0x752, p);
        volatile uint8_t* dst = reinterpret_cast<volatile uint8_t*>(static_cast<uintptr_t>(p));
        uint8_t ch;
        do {
            ch = *src++;
            *dst++ = ch;
        } while (ch != 0);
    }
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 8u) h2::callThis<uint32_t>(0x005C0240, stream, bits(self) + 0x746u, 1u);
    if ((h2::callThis<uint32_t>(0x005BF8E0, stream) & 0xFFu) == 8u) h2::callThis<uint32_t>(0x005C0240, stream, bits(self) + 0x74Au, 1u);

    uint32_t eax = 0;
    const uint32_t h1 = rd<uint32_t>(self, 0x746);
    const uint32_t g1 = h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), h1);
    eax = g1;
    if (g1 != 0u) {
        void* const go = reinterpret_cast<void*>(static_cast<uintptr_t>(g1));
        const uint32_t r = h2::vcall<uint32_t>(go, 115, 0x00100001u);
        eax = r;
        if ((r & 0xFFu) == 0u) {
            const uint32_t o = h2::vcall<uint32_t>(self, 113, bits(s1), 1u);
            eax = h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(o)));
            eax = h2::callThis<uint32_t>(0x005B28D0, s1);
        }
    }
    const uint32_t h2v = rd<uint32_t>(self, 0x74A);
    const uint32_t g2 = h2::callThis<uint32_t>(0x00424330, rdp(h2::gp(0x006A8C64), 0x98), h2v);
    eax = g2;
    if (g2 != 0u) {
        void* const go = reinterpret_cast<void*>(static_cast<uintptr_t>(g2));
        const uint32_t r = h2::vcall<uint32_t>(go, 115, 0x00100001u);
        eax = r;
        if ((r & 0xFFu) == 0u) {
            const uint32_t o = h2::vcall<uint32_t>(self, 113, bits(s1), 1u);
            eax = h2::callThis<uint32_t>(0x005B3060, reinterpret_cast<void*>(static_cast<uintptr_t>(o)));
            eax = h2::callThis<uint32_t>(0x005B28D0, s1);
        }
    }
    if ((g1 == 0u) != (g2 == 0u)) {
        h2::vcall<uint32_t>(self, 113, bits(s2), 1u);
        eax = h2::callThis<uint32_t>(0x005B28D0, s2);
    }
    return ZTRACKLNKHM2_vf110_CallEax0(h2::resolveCall(0x005BF900), bits(stream), eax);
}

} // namespace h2::impl
