// ZEngineDataBase::LoadMsgs -- 0x00420BC0 -- read the 0x402 message strings of a saved game a1 into this+0xC37 (one heap copy each) and rebuild the message hash table
// at this+0x1C3F (open addressing: a used-bit array, (string, index) pairs, a running average probe length).
//
//   uint32_t __thiscall ZEngineDataBase_LoadMsgs(ZEngineDataBase* this, ZLoadGame* a1);       // RET 4; EAX = 0x402 (the loop counter at the exit) on the only path
//
//   a1.vf3(4);  0x00420B20(this);                                                    // +0xC, 1 arg (RET 4 inferred); ClearMsgs (thiscall, no args)
//   m = 0x004DFA10(0x20);                                                            // cdecl alloc
//   if (m) { 0x005C16E0(m, 0x402);  e = m[8];  m[0] = 0x0063F4D8; m[0x1C] = 0; m[0x18] = 0;          // hash ctor (RET 4)
//            if (e != m[0xC]) { if (e) { free(0); free(m[4]); }                     // 0x004029D0 cdecl (the first free gets the 0 just stored in m[0x18], kept in EDI)
//                               m[0x18] = alloc(m[0xC] * 8);  m[4] = alloc((m[0xC] >> 5) * 4);  m[8] = m[0xC]; }
//            n = m[8]; m[0x10] = m[0x14] = 0; zero n*8 bytes at m[0x18] (rep stosd + rep stosb); zero (n>>5)*4 bytes at m[4]; m[0] = 0x0063F4C0; }
//   this[0x1C3F] = m;
//   for (i = 0, p = this + 0xC37; i < 0x402; ++i, p += 4) {
//       a1->0x0042BFA0(&s);  if (!s) continue;                                      // thiscall RET 4: reads one string (s = heap copy or 0)
//       *p = d = 0x004140C0(ECX = [0x006A8C64], strlen(s) + 1);  strcpy(d, s);      // the global's VALUE is the `this` of the allocator (not dereferenced here)
//       M = this[0x1C3F];  if (M[0x10] >= M[8]) 0x005C17E0(M);                      // grow (thiscall, no args)
//       M.vf4(p, &k, &st);  h = 0x005C17F0(M, k);  step = 0x005C1820(M, st);      // vf4 = 0x00425090 (RET 0xC); hash (RET 4); step (RET 4)
//       probes = 0;
//       if (bit(M[4], h)) for (;;) { if ((uint8_t)M.vf5(M[0x18] + h*8, p)) break;   // vf5 = 0x00424BE0 (RET 8), only AL is tested
//                                    n = M[8]; h = (h + step) & (n - 1); ++probes;
//                                    if (probes > n) { 0x005C17E0(M); 0x00424F30(M, p, i, 1); }   // thiscall RET 0xC
//                                    if (!bit(M[4], h)) break; }                    // M[4] re-read
//       if (probes > M[0x14]) M[0x14] = probes;
//       t = M[0x18];  M[0x1C] = (float)((double)probes * [0x0063F4BC] + M[0x1C] * [0x0063F4B8]);   // FILD qword / FMUL / FLD / FMUL / FADDP / FSTP (in __asm)
//       t[h*8] = *p;  M[0x18][h*8+4] = i;  if (!bit(M[4], h)) { set it; ++M[0x10]; }
//       ++this[0x1C43];  free(s);
//   }
//   return 0x402;
//
// Callee-EAX: no call's result reaches the returned EAX; the results used as values (0x004140C0, 0x005C17F0, 0x005C1820, 0x004DFA10) are written by those callees on every path.
// FRAME (R2): the original reserves 0x24 bytes of locals; s, k and st are at +0xC, +0x10, +0x14 of it: `fr[9]` (dwords) keeps that layout.
// The SEH frame / state variable is not reproduced. UNCHECKED by the lab: a1.vf3's pop count (1 push, the frame is ESP-relative afterwards, so 4 is implied).
// Global read: 0x006A8C64 (its value is passed as ECX to 0x004140C0). Verified in the function lab (tests/lab/ZEngineDataBase_LoadMsgs.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline bool Bit(const void* M, uint32_t h) {
    const uint32_t w = h2::rd<uint32_t>(h2::rdp(M, 4), (h >> 5) * 4u);
    return (w & (1u << (h & 31u))) != 0;
}
// M[0x1C] = (float)(FILD qword probes * float[0x63F4BC] + float M[0x1C] * float[0x63F4B8])
inline void UpdateAvg(void* M, uint32_t probes) {
    uint32_t q[2] = {probes, 0u};
    __asm {
        mov   ecx, M
        fild  qword ptr [q]
        fmul  dword ptr ds:[63F4BCh]
        fld   dword ptr [ecx + 1Ch]
        fmul  dword ptr ds:[63F4B8h]
        faddp st(1), st
        fstp  dword ptr [ecx + 1Ch]
    }
}
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadMsgs(void* self, void* /*edx*/, void* a1) {
    uint32_t fr[9];
    uint32_t* const s = &fr[3];
    uint32_t* const k = &fr[4];
    uint32_t* const st = &fr[5];
    h2::vcall<uint32_t>(a1, 3, 4u);
    h2::callThis<uint32_t>(0x00420B20, self);
    void* const m = h2::callCdecl<void*>(0x004DFA10, 0x20u);
    if (m != nullptr) {
        h2::callThis<uint32_t>(0x005C16E0, m, 0x402u);
        const uint32_t e = h2::rd<uint32_t>(m, 8);
        const bool same = (e == h2::rd<uint32_t>(m, 0xC));
        h2::wr<uint32_t>(m, 0, 0x0063F4D8u);
        h2::wr<uint32_t>(m, 0x1C, 0u);
        h2::wr<uint32_t>(m, 0x18, 0u);
        if (!same) {
            if (e != 0) {
                h2::callCdecl<uint32_t>(0x004029D0, 0u);
                h2::callCdecl<uint32_t>(0x004029D0, h2::rd<uint32_t>(m, 4));
            }
            const uint32_t a = h2::callCdecl<uint32_t>(0x004DFA10, h2::rd<uint32_t>(m, 0xC) << 3);
            const uint32_t sz = (h2::rd<uint32_t>(m, 0xC) >> 5) << 2;
            h2::wr<uint32_t>(m, 0x18, a);
            h2::wr<uint32_t>(m, 4, h2::callCdecl<uint32_t>(0x004DFA10, sz));
            h2::wr<uint32_t>(m, 8, h2::rd<uint32_t>(m, 0xC));
        }
        const uint32_t n = h2::rd<uint32_t>(m, 8);
        const uint32_t bytes1 = n << 3;
        h2::wr<uint32_t>(m, 0x10, 0u);
        h2::wr<uint32_t>(m, 0x14, 0u);
        {
            uint8_t* d = static_cast<uint8_t*>(h2::rdp(m, 0x18));
            for (uint32_t j = 0; j < (bytes1 >> 2); ++j, d += 4) h2::wr<uint32_t>(d, 0, 0u);
            for (uint32_t j = 0; j < (bytes1 & 3u); ++j, ++d) *d = 0;
        }
        {
            const uint32_t bytes2 = (h2::rd<uint32_t>(m, 8) >> 5) << 2;
            uint8_t* d = static_cast<uint8_t*>(h2::rdp(m, 4));
            for (uint32_t j = 0; j < (bytes2 >> 2); ++j, d += 4) h2::wr<uint32_t>(d, 0, 0u);
            for (uint32_t j = 0; j < (bytes2 & 3u); ++j, ++d) *d = 0;
        }
        h2::wr<uint32_t>(m, 0, 0x0063F4C0u);
    }
    h2::wr<uint32_t>(self, 0x1C3F, A(m));
    uint8_t* p = static_cast<uint8_t*>(self) + 0xC37;
    for (uint32_t i = 0; i < 0x402u; ++i, p += 4) {
        h2::callThis<uint32_t>(0x0042BFA0, a1, s);
        const uint8_t* const str = static_cast<const uint8_t*>(P(*s));
        if (str == nullptr) continue;
        uint32_t len = 0;
        while (str[len] != 0) ++len;
        uint8_t* const d = h2::callThis<uint8_t*>(0x004140C0, h2::gp(0x006A8C64), len + 1u);
        h2::wr<uint32_t>(p, 0, A(d));
        {
            uint32_t j = 0;
            uint8_t c;
            do { c = str[j]; d[j] = c; ++j; } while (c != 0);
        }
        void* const M = h2::rdp(self, 0x1C3F);
        if (!(h2::rd<uint32_t>(M, 0x10) < h2::rd<uint32_t>(M, 8))) h2::callThis<uint32_t>(0x005C17E0, M);
        h2::vcall<uint32_t>(M, 4, A(p), k, st);
        uint32_t h = h2::callThis<uint32_t>(0x005C17F0, M, *k);
        const uint32_t step = h2::callThis<uint32_t>(0x005C1820, M, *st);
        uint32_t probes = 0;
        if (Bit(M, h)) {
            for (;;) {
                const uint32_t slot = h2::rd<uint32_t>(M, 0x18) + h * 8u;
                if ((h2::vcall<uint32_t>(M, 5, slot, A(p)) & 0xFFu) != 0) break;
                const uint32_t n = h2::rd<uint32_t>(M, 8);
                h = (h + step) & (n - 1u);
                ++probes;
                if (probes > n) {
                    h2::callThis<uint32_t>(0x005C17E0, M);
                    h2::callThis<uint32_t>(0x00424F30, M, A(p), i, 1u);
                }
                if (!Bit(M, h)) break;
            }
        }
        if (probes > h2::rd<uint32_t>(M, 0x14)) h2::wr<uint32_t>(M, 0x14, probes);
        void* const t = h2::rdp(M, 0x18);
        UpdateAvg(M, probes);
        h2::wr<uint32_t>(t, h * 8u, h2::rd<uint32_t>(p, 0));
        h2::wr<uint32_t>(h2::rdp(M, 0x18), h * 8u + 4u, i);
        {
            uint8_t* const w = static_cast<uint8_t*>(h2::rdp(M, 4)) + (h >> 5) * 4u;
            const uint32_t mask = 1u << (h & 31u);
            const uint32_t v = h2::rd<uint32_t>(w, 0);
            if ((mask & v) == 0) {
                h2::wr<uint32_t>(w, 0, v | mask);
                h2::wr<uint32_t>(M, 0x10, h2::rd<uint32_t>(M, 0x10) + 1u);
            }
        }
        h2::wr<uint32_t>(self, 0x1C43, h2::rd<uint32_t>(self, 0x1C43) + 1u);
        h2::callCdecl<uint32_t>(0x004029D0, *s);
    }
    return 0x402u;
}

} // namespace h2::impl
