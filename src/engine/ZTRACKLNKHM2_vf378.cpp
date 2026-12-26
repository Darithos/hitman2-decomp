// ZTRACKLNKHM2 vtable slot 378 -- 0x0050A6D0 -- walk a list of tracked events (entries of 0x20+ bytes) and, for each entry of a known type, send the engine message of that type about it
// (0x0043E820), unless a per-type test says the entry is too far / the object is busy.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf378(ZTRACKLNKHM2* this, ZLIST* list);       // RET 4; EAX = see below (entryEax: the null-list path never writes EAX)
//   entry (ESI): [0..8] vec3 position, [0x0C] int type (1..11), [0x10] float distance, [0x14] engine handle, [0x1C] dword
//
//   if (list == 0) return entryEax;                         // `test ebx,ebx; jz exit`: the caller's EAX is returned UNCHANGED (hook: entryEax = the stub's copy of the caller's EAX)
//   list.vf18(&I);  e = list.vf21(&I);                      // `call [vtable+0x48]` / `[+0x54]`, 1 arg (&I, 12 bytes of the frame), RET 4: begin / next, EAX = the entry or 0
//   while (e) {
//        P = callThis(0x00424330, [[0x006A8C64]+0x98], [e+0x14]);        // engine lookup (RET 4): the object of the entry
//        if (P == this) { h = [0x006A8C88]; if (h) h(); else INT3; }      // assertion hook (g_pInt3Handler): `call eax` / int3 and the original goes on
//        idx = [e+0x0C] - 1;  if (idx > 10) return idx;               // unsigned: EAX = [e+0xC]-1 at the exit
//        switch (idx) {                                                  // jump table 0x0050A958 (11 entries): idx 0,1,2,6 plain; 3, 4 with object tests; 5,7,8,9,10 with a distance test
//          case 0:  s = 0x00686870; send;   case 1: s = 0x00686860; send;   case 2: s = 0x00686840; send;   case 6: s = 0x00686850; send;
//          case 3:  s = 0x0068682C;  lim = 500.0f;  o = lookup([e+0x14]);
//                   if (o && (o.vf115(0x2003E8) & 0xFF) && (o.vf261() & 0xFF)) lim = [0x00640A60] (1000.0f);
//                   if (lim < [e+0x10]) next;                          // FCOMP + `test ah,5; jnp`: skip only for an exact ordered less
//                   if (P && (P.vf115(0x80200014) & 0xFF) && ([P+0x440] & 0x100)) next;
//                   send;
//          case 4:  o = lookup([e+0x14]);  if (o && (o.vf115(0x2003E8) & 0xFF) && (o.vf264() & 0xFF)) next;     // slots 261 / 264: `call [vtable+0x414]` / `[+0x420]`, no args
//                   s = 0x0068681C;  if ([e+0x10] > 1000.0f) next;  send;                                  // FCOMP + `test ah,0x41; jz`: skip only when ordered greater
//          case 5:  s = 0x00686808;  if ([e+0x10] > 1500.0f) next;  send;                                  // 1500 = [0x00647C38], 700 = [0x00647C3C]
//          case 7:  s = 0x006867F0;  if ([e+0x10] >  700.0f) next;  send;
//          case 8, 9:  s = 0x006867D8;  if (> 700.0f) next;  send;       case 10:  s = 0x006867D8;  if (> 1500.0f) next;  send;
//        }
//        send:  M = { [e], [e+4], [e+8], float([e+0x10] * (double)[0x00647C30]), [e+0x14], [e+0x1C] };      // 24-byte frame struct; FLD m32 / FMUL m64 / FSTP m32
//               id = callThis(0x004206E0, engine, s, 0, 0x0068E0BC, 0x2A4);  callThis(0x0043E820, this, id, &M);          // RET 16 / RET 8
//        next:  e = list.vf21(&I);      (the list object is re-read through its vtable each time)
//   }
//   return 0;
//
// EAX AT THE RET: (a) null list: entryEax unchanged; (b) the first or a later `vf21` returned 0: 0; (c) an unknown type: type-1. The slot-21 targets of every class write all of EAX first
// (tools/audit_callee_eax.py: leaky=False), the 0x00424330 lookup (tail jump) too; the slot 115 / 261 / 264 / handler results are only tested in AL (0x004070F0 is `xor al,al`) or ignored.
// x87: the product [e+0x10] * (double)[0x00647C30] is the original's FLD m32 / FMUL m64 / FSTP m32 in an __asm helper (the live precision control); the compares are plain C++ compares of a
// float against a float: FLD m32 / FCOMP m32 (SNaN: FLD quiets it; unordered goes the way the original's flag tests send it, checked in the lab with NaN distances).
// R2: the frame is `sub esp,0x30`: spill of P at +0, `this` at +4, the 500.0f limit at +8, the iterator I (12 bytes) at +0xC and the message M (24 bytes) at +0x18: one 0x30-byte struct.
// Unchecked by the lab: the real handler 0x006A8C88 (assumed `void()` reading no register; the original enters it with EAX = its address) -- mocked; the real engine functions.
// Globals: 0x006A8C64 (g_pSysInterface pointer, read before each engine use, used unchecked; engine +0x98), 0x006A8C88 (read only when P == this).
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf378.cpp, entryEax path through lab::EaxThunk); also FNLAB_PC=24 / 53 / 64.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P_(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline const void* engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }

struct TrackFrame {
    uint32_t spillP;    // 0x00
    uint32_t thisp;     // 0x04
    float    lim;       // 0x08
    uint32_t I[3];      // 0x0C
    uint32_t M[6];      // 0x18 .. 0x30
};
static_assert(sizeof(TrackFrame) == 0x30, "frame must be the original's 0x30 bytes");

// `mov eax,[0x006A8C88]; test eax,eax; jz int3; call eax`   (the handler pointer is passed in)
__declspec(naked) void __stdcall ZTRACKLNKHM2_vf378_Int3Handler(uint32_t h) {
    __asm {
        mov  eax, [esp + 4]
        test eax, eax
        jz   L_int3
        call eax
        ret  4
    L_int3:
        int  3
        ret  4
    }
}
// *dst = float( (double)*src * double[0x00647C30] )   fld [src]; fmul qword [c]; fstp [dst]
__declspec(noinline) void scaleDist(uint32_t* dst, const float* src) {
    __asm {
        mov  eax, src
        mov  edx, dst
        fld  dword ptr [eax]
        fmul qword ptr ds:[0x00647C30]
        fstp dword ptr [edx]
    }
}
inline float fAt(const void* p, uintptr_t off) { float f; memcpy(&f, static_cast<const uint8_t*>(p) + off, 4); return f; }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf378(void* self, uint32_t entryEax, void* list) {
    TrackFrame f;
    f.thisp = A(self);
    if (list == nullptr) return entryEax;
    h2::vcall<uint32_t>(list, 18, A(f.I));
    uint32_t e = h2::vcall<uint32_t>(list, 21, A(f.I));
    if (e == 0u) return 0u;
    for (;;) {
        const void* const ent = P_(e);
        const uint32_t P = h2::callThis<uint32_t>(0x00424330, engine(), rd<uint32_t>(ent, 0x14));
        f.spillP = P;
        if (P == A(self)) ZTRACKLNKHM2_vf378_Int3Handler(h2::g<uint32_t>(0x006A8C88));
        const uint32_t idx = rd<uint32_t>(ent, 0x0C) - 1u;
        if (idx > 10u) return idx;
        uint32_t s = 0u;
        bool send = true;
        switch (idx) {
            case 0: s = 0x00686870u; break;
            case 1: s = 0x00686860u; break;
            case 2: s = 0x00686840u; break;
            case 6: s = 0x00686850u; break;
            case 3: {
                s = 0x0068682Cu;
                f.lim = 500.0f;
                const uint32_t o = h2::callThis<uint32_t>(0x00424330, engine(), rd<uint32_t>(ent, 0x14));
                float lim = f.lim;
                if (o != 0u && (h2::vcall<uint32_t>(P_(o), 115, 0x002003E8u) & 0xFFu) != 0u && (h2::vcall<uint32_t>(P_(o), 261) & 0xFFu) != 0u) lim = h2::g<float>(0x00640A60);
                if (lim < fAt(ent, 0x10)) { send = false; break; }
                if (P != 0u && (h2::vcall<uint32_t>(P_(P), 115, 0x80200014u) & 0xFFu) != 0u && (rd<uint32_t>(P_(P), 0x440) & 0x100u) != 0u) send = false;
                break;
            }
            case 4: {
                const uint32_t o = h2::callThis<uint32_t>(0x00424330, engine(), rd<uint32_t>(ent, 0x14));
                if (o != 0u && (h2::vcall<uint32_t>(P_(o), 115, 0x002003E8u) & 0xFFu) != 0u && (h2::vcall<uint32_t>(P_(o), 264) & 0xFFu) != 0u) { send = false; break; }
                s = 0x0068681Cu;
                if (fAt(ent, 0x10) > h2::g<float>(0x00640A60)) send = false;
                break;
            }
            case 5: s = 0x00686808u; if (fAt(ent, 0x10) > h2::g<float>(0x00647C38)) send = false; break;
            case 7: s = 0x006867F0u; if (fAt(ent, 0x10) > h2::g<float>(0x00647C3C)) send = false; break;
            case 8:
            case 9: s = 0x006867D8u; if (fAt(ent, 0x10) > h2::g<float>(0x00647C3C)) send = false; break;
            default: s = 0x006867D8u; if (fAt(ent, 0x10) > h2::g<float>(0x00647C38)) send = false; break;      // idx 10
        }
        if (send) {
            f.M[0] = rd<uint32_t>(ent, 0);
            f.M[1] = rd<uint32_t>(ent, 4);
            f.M[2] = rd<uint32_t>(ent, 8);
            scaleDist(&f.M[3], reinterpret_cast<const float*>(static_cast<const uint8_t*>(ent) + 0x10));
            f.M[4] = rd<uint32_t>(ent, 0x14);
            f.M[5] = rd<uint32_t>(ent, 0x1C);
            const uint32_t id = h2::callThis<uint32_t>(0x004206E0, engine(), s, 0u, 0x0068E0BCu, 0x2A4u);
            h2::callThis<uint32_t>(0x0043E820, P_(f.thisp), id, A(f.M));
        }
        e = h2::vcall<uint32_t>(list, 21, A(f.I));
        if (e == 0u) return 0u;
    }
}

} // namespace h2::impl
