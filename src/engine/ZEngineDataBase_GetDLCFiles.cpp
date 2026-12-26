// ZEngineDataBase::GetDLCFiles -- 0x0041E360 -- register the downloadable-content files: either every item of a ZWINOBJSPRITEHOLDER list (a1 == null) or the strings stored in the 'DLCF'
// chunk of a chunk file a1.
//
//   uint32_t __thiscall ZEngineDataBase_GetDLCFiles(ZEngineDataBase* this, CHUNKFILE* a1);       // RET 4; EAX = the result of the LAST call 0x00422B70 (see below)
//
//   if (a1 == null) {
//       L = list(0x005AFBB0(&L, 0x20, 0));  L.vf18(&X) = 0x005AE270(&L, &X);  eax = 0x005AE2D0(&L, &X);                // iterator begin / next (thiscall, RET 4); X = 12-byte iterator
//       while (X[0] != 0) { 0x0041E350(this, eax);  eax = 0x005AE2D0(&L, &X); }                                        // AddDlc(this, item): a thunk to sys.vf15 (ECX reloaded from [0x006A8C64])
//       eax = 0x005AFC30(&L);                                                                                           // ~L (writes EAX on every path)
//   } else {
//       e = a1[1]; (e must be negative or the original reads address 4: crash, not reproduced separately -> we crash at the same read)
//       p = (e & 0x40000000) ? a1 + a1[4]*4 + 0x14 : a1 + 0x10;   n = a1[3];                                           // chunk list, n = chunk count (signed, > 0)
//       find the chunk whose first dword is 0x46434C44 ("DLCF"): while ([p] != DLCF) { p += p[1] & 0x3FFFFFFF; if (--n <= 0) -> crash path }
//       h = p[1]; k = h & 0xC0000000;  s = (k in {0x40000000, 0x80000000, 0xC0000000}) ? p + p[2] : p + 8;            // string data
//       size = (k != 0) ? (h & 0x3FFFFFFF) - p[2] : h - 8;
//       count = size == 0 ? 0 : (k == 0x40000000 ? p[3] : k == 0xC0000000 ? p[4] : 1);
//       if (count != 0) { denom = (float)(count - 1);                                                                   // FILD / FSTP float
//           i = 0; do {
//               0x00422CF0(this, 1, 0, (float)((double)i / denom));  (RET 12, float result in ST0 popped)               // FILD i; FDIV denom; FSTP float -- done in __asm (live precision control)
//               len = strlen(s);  if (0x00619070(s - 3 + len, 0x0068458C) != 0) {                                       // cdecl, 2 args (the string at s is re-measured after each call)
//                   len = strlen(s);  if (0x00619070(s - 3 + len, 0x00684588) != 0) 0x0041E350(this, s); }
//               s += strlen(s) + 1;  ++i;
//           } while (i != count);
//       }
//       eax = count;
//   }
//   return 0x00422B70(ECX = this, EAX = eax);                    // CreateGeomClassInfoData: returns its ENTRY EAX when [0x006A8C6C] == 0 -> naked thunk with EAX preloaded:
//                                                                // path a1 == null: the result of ~L; path a1 != null: count (the register EAX holds the count at the loop exit, 0 for count == 0).
//
// FRAME (R2): the original reserves 0x34 bytes of locals (E-0x40 .. E-0xC): [0] this, [4] i, [8] denom, [0xC..0x18) X, [0x18..0x34) L (0x1C bytes). `frame[0x34]` has the same layout.
// The SEH frame and the dead stores (state variable, the argument slot [esp+0x54]) are not reproduced.
// NOT DRIVABLE in the lab (page 0 cannot be mapped): the paths into 0x0041E438 (`xor edx,edx; mov eax,[edx+4]`: a1[1] >= 0, a1 list pointer null, a1[3] <= 0, or the 'DLCF' chunk not found), which
// crash in the original; we perform the same read (address 4) and so crash alike. 0x0041E41A (`xor ecx,ecx`) is dead code (the sign test has already failed). Both are therefore outside the
// 100% instruction coverage.
// UNCHECKED by the lab: that the slot behind AddDlc (sys.vf15) pops exactly one argument; the class of the list (vf18/vf20 RET counts).
// Verified in the function lab (tests/lab/ZEngineDataBase_GetDLCFiles.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t SLen(uint32_t s) {
    const uint8_t* p = static_cast<const uint8_t*>(P(s));
    uint32_t n = 0;
    while (p[n] != 0) ++n;
    return n;
}

// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx ; ret 12      -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall GetDLCFiles_CallThisEax(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}

// FILD dword [i] ; FDIV dword [denom] ; FSTP dword [out]        (the live x87 precision control applies, as in the original)
inline void Frac(int32_t i, float denom, float* out) {
    __asm {
        fild  dword ptr [i]
        fdiv  dword ptr [denom]
        mov   eax, out
        fstp  dword ptr [eax]
    }
}
inline float CountToFloat(int32_t v) {
    float r;
    __asm {
        fild  dword ptr [v]
        fstp  dword ptr [r]
    }
    return r;
}
} // namespace

uint32_t __fastcall ZEngineDataBase_GetDLCFiles(void* self, void* /*edx*/, void* a1) {
    uint8_t frame[0x34];
    void* const X = frame + 0xC;
    void* const L = frame + 0x18;
    uint32_t eax;
    if (a1 == nullptr) {
        h2::callThis<uint32_t>(0x005AFBB0, L, 0x20u, 0u);
        h2::callThis<uint32_t>(0x005AE270, L, A(X));
        eax = h2::callThis<uint32_t>(0x005AE2D0, L, A(X));
        if (h2::rd<uint32_t>(X, 0) != 0) {
            do {
                h2::callThis<uint32_t>(0x0041E350, self, eax);
                eax = h2::callThis<uint32_t>(0x005AE2D0, L, A(X));
            } while (h2::rd<uint32_t>(X, 0) != 0);
        }
        eax = h2::callThis<uint32_t>(0x005AFC30, L);
    } else {
        const uint32_t base = A(a1);
        const uint32_t e = h2::rd<uint32_t>(a1, 4);
        uint32_t chunk = 0;                                                   // edx
        bool found = false;
        if (static_cast<int32_t>(e) < 0) {
            uint32_t p = (e & 0x40000000u) ? base + h2::rd<uint32_t>(a1, 0x10) * 4u + 0x14u : base + 0x10u;
            const int32_t n0 = static_cast<int32_t>(h2::rd<uint32_t>(a1, 0xC));
            if (p != 0 && n0 > 0) {
                int32_t n = n0;
                do {
                    if (h2::rd<uint32_t>(P(p), 0) == 0x46434C44u) { found = true; break; }
                    p += h2::rd<uint32_t>(P(p), 4) & 0x3FFFFFFFu;
                    --n;
                } while (n > 0);
                chunk = p;
            }
        }
        if (!found) {
            volatile const uint32_t* const bad = reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(4));    // mov eax,[edx+4] with edx == 0: the original crashes here
            const uint32_t crash = *bad;
            (void)crash;
            return 0;
        }
        const uint32_t hdr = h2::rd<uint32_t>(P(chunk), 4);
        const uint32_t k = hdr & 0xC0000000u;
        const bool flagged = (k == 0x40000000u || k == 0x80000000u || k == 0xC0000000u);
        uint32_t s = flagged ? h2::rd<uint32_t>(P(chunk), 8) + chunk : chunk + 8u;
        uint32_t size = flagged ? (hdr & 0x3FFFFFFFu) - h2::rd<uint32_t>(P(chunk), 8) : hdr - 8u;
        uint32_t count;
        if (size == 0) count = 0;
        else if (k == 0x40000000u) count = h2::rd<uint32_t>(P(chunk), 0xC);
        else if (k == 0xC0000000u) count = h2::rd<uint32_t>(P(chunk), 0x10);
        else count = 1;
        if (count != 0) {
            const float denom = CountToFloat(static_cast<int32_t>(count - 1u));
            uint32_t i = 0;
            do {
                float fr;
                Frac(static_cast<int32_t>(i), denom, &fr);
                uint32_t bits;
                memcpy(&bits, &fr, 4);
                h2::callThis<float>(0x00422CF0, self, 1u, 0u, bits);
                uint32_t len = SLen(s);
                const uint32_t eb = s - 3u;
                if (h2::callCdecl<uint32_t>(0x00619070, eb + len, 0x0068458Cu) != 0) {
                    len = SLen(s);
                    if (h2::callCdecl<uint32_t>(0x00619070, eb + len, 0x00684588u) != 0) h2::callThis<uint32_t>(0x0041E350, self, s);
                }
                s += SLen(s) + 1u;
                ++i;
            } while (i != count);
        }
        eax = count;
    }
    return GetDLCFiles_CallThisEax(h2::resolveCall(0x00422B70), A(self), eax);
}

} // namespace h2::impl
