// ZActionArbiter vtable slot 6 -- 0x004631E0 -- load-game reader: read the arbiter's saved fields from a ZLoadGame stream through the `operator>>` overloads.
//
//   uint8_t(AL) __thiscall ZActionArbiter_vf006(ZActionArbiter* this, ZLoadGame* in);          // RET 4; AL = 0 (base reader failed) / 1; bits 8..31 = see EAX below
//
// Everything below is `in >> field` chains: the callee `operator>>(ZLoadGame* this, T* p)` (0x0042BDE0 int*, 0x0042BE20 bool*, 0x0042C010 REFTAB*, 0x0042BF60 char*, 0x0042BFA0 char**)
// is __thiscall, ONE stack argument (RET 4), and returns its `this` (`mov eax,esi`); the next `>>` of a chain takes that result as ECX (`mov ecx,eax`). All five end in `MOV EAX,ESI`
// so they write the FULL EAX on every path (checked in their asm).
//
//   if (!(0x00444F50(this /*ECX unchanged*/, in) & 0xFF)) return <EAX of 0x00444F50, as it is>;   // base-class reader (ZLIST_vf006), __thiscall RET 4; `test al,al`
//   r = in >> (this+0x38) >> (this+0x3C);                                              // 0x42BDE0 x2 (the SECOND link's pointer arg is the field kept in EBX)
//   if (this->0x34 == 0) { h = [0x006A8C88]; if (h) h(); else INT3; }                  // (global read once; INT3 then continues with the code below)
//   else {
//       count = this->0x3C (read ONCE before the loop: `mov eax,[ebx]`), `test eax,eax; jle` SIGNED: count <= 0 skips the loop
//       do { p = this->0x34 + 0x14*i;                                                  //   [esi+0x34] is RE-READ in every iteration
//            in >> p >> p+4 >> p+8 >> p+0xC >> p+0x10;                                 //   five 0x42BDE0 calls chained through EAX -> ECX
//            ++i;  } while (i < this->0x3C);                                           //   [esi+0x3C] is RE-READ after every iteration (signed compare, `jl`)
//   }
//   in >> (REFTAB*)(this+0x40);                                                        // 0x42C010, ECX = `in` (the ORIGINAL ebp, not a chain)
//   in >> +0xED >> +0xF1 >> +0xF5 >> +0xF9;   in >> +0xFD >> +0x101 >> +0x105 >> +0x109;   // 0x42BDE0 chains (each starts on `in`)
//   in >> +0x10D (0x42BDE0) >> (char**)(this+0x111) (0x42BFA0);
//   s = 0x005B3060(this+0x115);   /* __thiscall, no args, plain RET: `mov eax,[ecx]` = the dword at this+0x115 */
//   in >> (char*)s (0x42BF60) >> +0x195 >> +0x199 >> +0x19D >> +0x1A1;                 // 0x42BF60 takes the char* VALUE; then 4 x 0x42BDE0
//   in >> +0x1A5;                                                                      // 0x42BDE0 on `in`
//   r = in >> (bool*)(this+0x1AD) >> (bool*)(this+0x1AE) (0x42BE20 x2) >> +0x1AF (0x42BDE0);
//   return (r & 0xFFFFFF00) | 1;                                                       // `mov al,1` after the last call: the upper 24 bits are that call's result (= `in`)
// EAX AT THE RET: early path: the full EAX of 0x00444F50 (AL = 0). Normal path: the result of the LAST 0x0042BDE0 (it is `in` in the game: `mov eax,esi`) with AL replaced by 1.
// Callee-EAX audit: 0x42BDE0/0x42BE20/0x42C010/0x42BF60/0x42BFA0 write EAX on every path; 0x5B3060 writes EAX; 0x444F50's EAX is overwritten at its first instruction by `mov eax,fs:[0]`
// (the original's entry EAX never reaches it), so no preload thunk is needed; this reimplementation returns its result unmodified.
// The MSVC exception frame of 0x444F50 belongs to the callee (not part of this function; this one has no frame).
//
// NOT CHECKED BY THE LAB (assumptions): (1) all callees are mocked (0x444F50 is SEH-framed and calls the stream's virtuals), the lab mocks write scripted bytes into the pointer arguments and
// change this+0x34 / this+0x3C mid-loop to prove the re-reads; (2) the INT3 path in the game raises EXCEPTION_BREAKPOINT without a debugger (the lab resumes after it with a vectored handler
// in both runs); the original keeps `this`/`in` in ESI/EBP/EBX/EDI across the calls, a C++ version does the same (callee-saved); (3) the handler at 0x006A8C88 is a no-argument function.
// Verified in the function lab (tests/lab/ZActionArbiter_vf006.cpp). Not hooked into the game.
#include <intrin.h>
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// `in >> field`: operator>>(this = in, &field); the callee's `this` result (EAX) is the ECX of the next link of the chain
inline const void* Op(uintptr_t fn, const void* in, const void* base, uintptr_t off) {
    return reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(fn, in, A32(static_cast<const uint8_t*>(base) + off))));
}
} // namespace

uint32_t __fastcall ZActionArbiter_vf006(void* self, void* /*edx*/, void* in) {
    const uint32_t base = h2::callThis<uint32_t>(0x00444F50, self, A32(in));
    if ((base & 0xFFu) == 0) return base;                                  // early `ret 4`: the callee's whole EAX

    const void* r;
    r = Op(0x0042BDE0, in, self, 0x38);
    r = Op(0x0042BDE0, r, self, 0x3C);
    if (h2::rd<uint32_t>(self, 0x34) == 0) {
        const uint32_t h = h2::g<uint32_t>(0x006A8C88);
        if (h != 0) reinterpret_cast<void(__cdecl*)()>(static_cast<uintptr_t>(h))();
        else __debugbreak();
    } else {
        int32_t count = h2::rd<int32_t>(self, 0x3C);                      // `mov eax,[ebx]`, tested once
        if (count > 0) {
            int32_t i = 0;
            uint32_t off = 0;
            do {
                const void* p = h2::rdp(self, 0x34);                      // re-read every iteration
                const uint8_t* e = static_cast<const uint8_t*>(p) + off;
                r = Op(0x0042BDE0, in, e, 0x00);
                r = Op(0x0042BDE0, r, e, 0x04);
                r = Op(0x0042BDE0, r, e, 0x08);
                r = Op(0x0042BDE0, r, e, 0x0C);
                r = Op(0x0042BDE0, r, e, 0x10);
                count = h2::rd<int32_t>(self, 0x3C);                      // re-read after the chain
                ++i;
                off += 0x14;
            } while (i < count);
        }
    }
    h2::callThis<uint32_t>(0x0042C010, in, A32(static_cast<const uint8_t*>(self) + 0x40));
    r = Op(0x0042BDE0, in, self, 0xED);
    r = Op(0x0042BDE0, r, self, 0xF1);
    r = Op(0x0042BDE0, r, self, 0xF5);
    r = Op(0x0042BDE0, r, self, 0xF9);
    r = Op(0x0042BDE0, in, self, 0xFD);
    r = Op(0x0042BDE0, r, self, 0x101);
    r = Op(0x0042BDE0, r, self, 0x105);
    r = Op(0x0042BDE0, r, self, 0x109);
    r = Op(0x0042BDE0, in, self, 0x10D);
    r = Op(0x0042BFA0, r, self, 0x111);
    const uint32_t s = h2::callThis<uint32_t>(0x005B3060, static_cast<const uint8_t*>(self) + 0x115);
    r = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x0042BF60, in, s)));
    r = Op(0x0042BDE0, r, self, 0x195);
    r = Op(0x0042BDE0, r, self, 0x199);
    r = Op(0x0042BDE0, r, self, 0x19D);
    r = Op(0x0042BDE0, r, self, 0x1A1);
    r = Op(0x0042BDE0, in, self, 0x1A5);
    (void)r;
    r = Op(0x0042BE20, in, self, 0x1AD);
    r = Op(0x0042BE20, r, self, 0x1AE);
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDE0, r, A32(static_cast<const uint8_t*>(self) + 0x1AF));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
