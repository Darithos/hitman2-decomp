// DBLK_LookupRemap -- 0x005BFAF0 -- dblk.cpp: walk the records of a data block and remap the reference fields in place
// (PS2 twin: DBLK::LookupRemap(unsigned int const* pGeomRefRemap, unsigned int lNrGeomRefs, unsigned int const* pMsgRemap, REFTAB* pSndRemap, bool bTestRefBits)).
//
//   uint32_t __thiscall DBLK_LookupRemap(DBLK* this, const uint32_t* geom, uint32_t nGeom, const uint32_t* msg, REFTAB* snd, bool bTest);   // RET 0x14
//   this+8 (current record) = this+0xC (first record)                                            (Reset)
//   while ((t = *cur) != 0xFF) {
//     switch (t & 0x3F) {
//       case 8:  remap the dword at cur+1                                                         (see Remap below)
//       case 9:  n = (dword at cur+1 >> 2) - 1; remap the n dwords at cur+5, cur+9, ...            (inlined GetLen: type 9 -> its length dword)
//       case 10: if (msg && (v = dword at cur+1)) dword at cur+1 = msg[v]
//       case 11: if (snd) { old = dword at cur+1; dword at cur+1 = 0; snd->vf18(&run) (RunInitNxtRef);
//                           for (e = snd->vf21(&run) (RunNxtRefPtr); e; e = snd->vf21(&run)) if (old == e[0]) { dword at cur+1 = e[1]; break; } }
//       case 12: if ((int)(v = dword at cur+1) > 4) { DBLK sub = {vtable 0x0065F614, (v & 0xFFFFFF) - 4, cur+5, cur+5};
//                                                      sub.LookupRemap(geom, nGeom, msg, 0, false); }  (direct recursive call 0x005BFAF0)
//     }
//     cur = this+8; this+8 = cur + 1 + len(cur)                                                   (Next: switch on the type, jump table 0x005BFDA8)
//   }
//   EAX = this+0xC (re-read), stored to this+8 (Reset)                                            -- all of EAX
//   Remap(q): v = *q; if (bTest && (int)v >= 0) skip; v &= 0x7FFFFFFF; if (!v) skip; *q = (v > nGeom) ? 0 : geom[v - 1];
//   len(type): 1 -> 8; 2, 3, 8, 10, 11 -> 4; 4, 5 -> strlen(cur+1) + 1; 7, 9, 12 -> dword at cur+1; 0, 6, 13.. -> 0.
//
// The three jump tables of the original (0x005BFD74 first switch, 0x005BFD88/0x005BFD9C and 0x005BFDA8/0x005BFDBC the inlined GetLen / Next) are C++ switches.
// Convention from the asm: ECX = this (read first), five stack arguments (the bool is pushed as a dword, only its low byte is read), RET 0x14.
// The virtual calls go to snd (a REFTAB: slot 18 = RunInitNxtRef(RefRun*), slot 21 = RunNxtRefPtr(RefRun*), both RET 4 in REFTAB 0x0063B438-family and LINKREFTAB families).
// The original's RefRun local is 12 bytes (esp+0x14..0x1F of its frame), its DBLK local 16 bytes: the same sizes here.
// Verified in the function lab (tests/lab/DBLK_LookupRemap.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t DBLK_LookupRemap_Len(const uint8_t* p) {
    uint8_t t = p[0];
    if (t != 0xFFu) t &= 0x3Fu;
    switch (t) {
    case 1: return 8u;
    case 2: case 3: case 8: case 10: case 11: return 4u;
    case 4: case 5: return (uint32_t)strlen((const char*)p + 1) + 1u;
    case 7: case 9: case 12: return h2::rd<uint32_t>(p, 1);
    default: return 0u;
    }
}
} // namespace

uint32_t __fastcall DBLK_LookupRemap(void* self, void* /*edx*/, const uint32_t* geom, uint32_t nGeom, const uint32_t* msg, void* snd, uint32_t bTest) {
    const bool test = (uint8_t)bTest != 0;
    auto remap = [&](uint8_t* q) {
        uint32_t v = h2::rd<uint32_t>(q, 0);
        if (test && (int32_t)v >= 0) return;
        v &= 0x7FFFFFFFu;
        if (!v) return;
        if (v > nGeom) h2::wr<uint32_t>(q, 0, 0u);
        else h2::wr<uint32_t>(q, 0, geom[v - 1]);
    };
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 0xC));
    for (;;) {
        uint8_t* p = (uint8_t*)h2::rdp(self, 8);
        if (p[0] == 0xFFu) break;
        switch (p[0] & 0x3Fu) {
        case 8:
            remap(p + 1);
            break;
        case 9: {
            uint8_t* q = p + 5;
            for (uint32_t n = (h2::rd<uint32_t>(p, 1) >> 2) - 1u; n != 0; --n, q += 4) remap(q);
            break;
        }
        case 10:
            if (msg) {
                const uint32_t v = h2::rd<uint32_t>(p, 1);
                if (v) h2::wr<uint32_t>(p, 1, msg[v]);
            }
            break;
        case 11:
            if (snd) {
                uint32_t run[3];                                     // RefRun (the original's esp+0x14..0x1F)
                const uint32_t old = h2::rd<uint32_t>(p, 1);
                h2::wr<uint32_t>(p, 1, 0u);
                h2::vcall<void>(snd, 18, (void*)run);                // RunInitNxtRef(&run), RET 4
                for (const uint32_t* e = h2::vcall<const uint32_t*>(snd, 21, (void*)run); e; e = h2::vcall<const uint32_t*>(snd, 21, (void*)run)) {
                    if (old == e[0]) { h2::wr<uint32_t>(p, 1, e[1]); break; }
                }
            }
            break;
        case 12: {
            const uint32_t v = h2::rd<uint32_t>(p, 1);
            if ((int32_t)v > 4) {
                uint32_t sub[4];                                     // DBLK local (the original's esp+0x20..0x2F)
                sub[0] = 0x0065F614u;
                sub[1] = (v & 0xFFFFFFu) - 4u;
                sub[2] = (uint32_t)(uintptr_t)(p + 5);
                sub[3] = (uint32_t)(uintptr_t)(p + 5);
                h2::callThis<uint32_t>(0x005BFAF0, sub, geom, nGeom, msg, 0u, 0u);
            }
            break;
        }
        default:
            break;
        }
        uint8_t* q = (uint8_t*)h2::rdp(self, 8);
        h2::wr<uint32_t>(self, 8, (uint32_t)(uintptr_t)(q + DBLK_LookupRemap_Len(q) + 1u));
    }
    const uint32_t r = h2::rd<uint32_t>(self, 0xC);
    h2::wr<uint32_t>(self, 8, r);
    return r;
}

} // namespace h2::impl
