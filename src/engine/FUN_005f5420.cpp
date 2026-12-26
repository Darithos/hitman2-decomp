// FUN_005f5420 -- 0x005F5420 -- sound.cpp (sound engine): rebuild the table of sound-path records of `this` (record type of 0x89 bytes, at this+0xC9, count at this+0xC5)
// from the sound objects of a list: for every element of list `b` it resolves the sound object, decides whether the listener `a` hears it directly, through a chain of
// rooms, or through a path found by 0x005F5E70, collects the distinct paths in a local table (deduplicated by their path ids) and stores the path index into the sound
// object; finally it reports the old records that no longer exist (sub-object vf1(j)) and copies the local table into this.
//
//   uint32_t __thiscall FUN_005f5420(void* this, void* a, void* b, void* c);   // RET 0xC; ECX read (ESI = this). Callers not checked (sound engine update).
//
//   o = [[g]+0x189C] (g = g_pSysInterface, read through the .rdata cell 0x006643D8);  r = o->vf48();  L40[0..2] = 0;  r->vf34(&L40);
//   this[0x10] = a[0x87];
//   this[0x18] = [[[g]+0x189C]+0x3D] ? 0x005F5CE0(this, a, &L40, this+0x14, this+0xC) (AL) : 0;
//   R[0] = { cnt 1, e[0] = a->vf203() ? (a->vf203(), this[0x18] ? 5 : 2) : (0x12345678, 3), dw[0] = e[0].a };  n = 1 (records in R)
//   if (b) { b->vf18(&it); cur = b->vf20(&it);
//     while (it[0]) {
//       obj = (*[0x00664450])([g]+0x98, cur) (SRefToPtr);  obj[0x80] = 0;
//       if (obj[0x38]) {
//         X = 0x005BF190((*[0x006643E4])([g]+0x98, obj[0x38])[8]) (GetOwnerRoom);
//         if (this[0x11F5] && !(flags 0x20 and a == [[g]+0x98][0xAD8]) && !this[0x1209] && ((flags & 4) || a == [[g]+0x98][0xAD8])) {
//           if (X == a)                    { obj.push(0);  c->vf1(cur);  b->vf17(&it); }
//           else if (room chain of obj[0x2C] (table at o+0x85A, 8 bytes per entry, next index at +4) reaches a) { obj.push(0);  c->vf1(cur);  b->vf17(&it); }
//           else if (0x005F5E70(this, X[0x87], a[0x87], &cnt, &tmp, &L4C, &L40) (AL)) {
//             if (X->vf203()) tmp.e[cnt] = (X->vf203(), 2), tmp.dw[cnt++] = 0;
//             idx = index of a record of R with the same ids, else { R[n] = tmp (flag 1, or flag 0 and id = index of a record of this with the same ids); idx = n++; }
//             obj.push(idx);  c->vf1(cur);  b->vf17(&it);
//           }
//         } else { c->vf1(cur);  b->vf17(&it); }
//       } else { c->vf1(cur);  b->vf17(&it); }
//       cur = b->vf20(&it);
//     } }
//   sub = this+0x19 (embedded object);  sub->vf3();  for (j = 0; j < this[0xC5]; ++j) if (no record of R has the ids of this record j) sub->vf1(j);
//   copy R[0..n) to this's records;  this[0xC5] = n;  return n > 0 ? this : n;     (n >= 1 always: the `n <= 0` return path is dead, see the test)
// EAX AT THE RET: `this` (the n <= 0 path would return n). Never a callee's result.
// Frame: the original keeps its locals in a 0x11EC-byte frame; Frame005f5420 below mirrors it from [esp+0x18] up (the counter written by 0x005F5E70, the list iterator,
// L40, the temporary record, the 32 records) so the callees get the same relative pointers and the same room (R2). The ORIGINAL copies frame bytes it never wrote into
// this (R[0].flag / R[0].id / R[0].e[0].c, tmp.id of a new record, the .c of entries 0x005F5E70 did not write): this body reads its own uninitialised frame at the same
// places (no initialiser on purpose).
// Virtual pops (= the pushes at every site, from the original's frame: the reads of [esp+0x1200..0x1208] / of its locals right after the calls): o vf48 0, r vf34 1,
// a / X vf203 0, b vf18 / vf20 / vf17 1, c vf1 1, sub vf3 0, sub vf1 1. Function-pointer calls through .rdata (thiscall, RET 4): [0x00664450] = 0x004242C0 SRefToPtr,
// [0x006643E4] = 0x00424330 GeomRefToPtr; each dword is read at its call.
// Alignment filler of the original not reproduced (C++ body): 0x005F580C (4 bytes, lea esp,[esp]), 0x005F581D (3, lea ecx,[ecx]), 0x005F585E (2, mov edi,edi),
// 0x005F58CD (3, lea ecx,[ecx]), 0x005F59EC (4, lea esp,[esp]); all executed.
// Verified in the function lab (tests/lab/FUN_005f5420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

#pragma pack(push, 1)
struct Ent005f5420 { uint32_t a, b, c; };
struct Rec005f5420 {                 // 0x89 bytes, packed
    uint8_t     flag;                // +0x00  1 = a new path, 0 = one this already has
    uint32_t    id;                  // +0x01  index of the matching record of this (flag 0)
    int32_t     dw[8];               // +0x05  path ids
    int32_t     cnt;                 // +0x25
    Ent005f5420 e[8];                // +0x29
};
struct Frame005f5420 {               // the original's frame from [esp+0x18] (ESP after the four register pushes)
    int32_t     cnt;                 // +0x18  entry count, written by 0x005F5E70
    uint8_t     gap1c[0x14];         // +0x1C  scalars the original keeps here (registers / C++ locals in this body)
    uint8_t     it[12];              // +0x30  list iterator of b
    uint32_t    o;                   // +0x3C
    uint32_t    l40[3];              // +0x40
    uint32_t    l4c;                 // +0x4C
    Rec005f5420 tmp;                 // +0x50
    uint8_t     gapd9[3];            // +0xD9
    Rec005f5420 R[32];               // +0xDC .. +0x11FB
};
#pragma pack(pop)
static_assert(sizeof(Rec005f5420) == 0x89, "record size");
static_assert(sizeof(Frame005f5420) == 0x11FC - 0x18, "frame size");

static inline void* Sys005f5420() { return h2::gp(h2::g<uint32_t>(0x006643D8)); }

// obj[0x84 + 4*obj[0x80]] = v; obj[0x80] += 1 (the count is read again for the increment, as in the original)
static inline void Push005f5420(void* obj, uint32_t v) {
    const int32_t i = h2::rd<int32_t>(obj, 0x80);
    h2::wr<uint32_t>(obj, 0x84 + 4 * i, v);
    h2::wr<int32_t>(obj, 0x80, h2::rd<int32_t>(obj, 0x80) + 1);
}

static inline bool SameIds005f5420(const int32_t* x, const void* y, int32_t n) {
    for (int32_t k = 0; k < n; ++k)
        if (x[k] != h2::rd<int32_t>(y, 4 * k)) return false;
    return true;
}

uint32_t __fastcall FUN_005f5420(void* self, void* /*edx*/, void* a, void* b, void* c) {
    Frame005f5420 f;                                                    // not initialised: see the header
    uint8_t* const me = static_cast<uint8_t*>(self);

    uint8_t* const o = static_cast<uint8_t*>(h2::rdp(Sys005f5420(), 0x189C));
    void* const r = h2::vcall<void*>(o, 48);
    f.l40[2] = 0; f.l40[1] = 0; f.l40[0] = 0;
    h2::vcall<uint32_t>(r, 34, static_cast<void*>(f.l40));
    h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(a, 0x87));
    if (h2::rd<uint8_t>(h2::rdp(Sys005f5420(), 0x189C), 0x3D) != 0)
        h2::wr<uint8_t>(self, 0x18, static_cast<uint8_t>(h2::callThis<uint32_t>(0x005F5CE0, self, a, static_cast<void*>(f.l40), me + 0x14, me + 0xC)));
    else
        h2::wr<uint8_t>(self, 0x18, 0);

    Rec005f5420& r0 = f.R[0];
    if (h2::vcall<uint32_t>(a, 203) != 0) {
        r0.cnt = 1;
        const uint32_t v = h2::vcall<uint32_t>(a, 203);
        r0.e[0].a = v;
        r0.dw[0] = static_cast<int32_t>(v);
        r0.e[0].b = h2::rd<uint8_t>(self, 0x18) != 0 ? 5u : 2u;
    } else {
        r0.cnt = 1;
        r0.e[0].a = 0x12345678u;
        r0.e[0].b = 3u;
        r0.dw[0] = 0x12345678;
    }

    int32_t n = 1;                                                      // records in f.R
    if (b != nullptr) {
        h2::vcall<uint32_t>(b, 18, static_cast<void*>(f.it));
        uint32_t cur = h2::vcall<uint32_t>(b, 20, static_cast<void*>(f.it));
        while (h2::rd<uint32_t>(f.it, 0) != 0) {
            void* const obj = h2::callThis<void*>(h2::g<uint32_t>(0x00664450), h2::rdp(Sys005f5420(), 0x98), cur);
            h2::wr<uint32_t>(obj, 0x80, 0);
            const uint32_t ref = h2::rd<uint32_t>(obj, 0x38);
            bool done = true;                                           // false: 0x005F5E70 said no, the element is neither added nor removed
            if (ref != 0) {
                void* const e = h2::callThis<void*>(h2::g<uint32_t>(0x006643E4), h2::rdp(Sys005f5420(), 0x98), ref);
                void* const X = h2::callThis<void*>(0x005BF190, h2::rdp(e, 8));
                if (h2::rd<uint32_t>(self, 0x11F5) != 0) {
                    const uint32_t fl = h2::rd<uint32_t>(obj, 0x3C);
                    uint32_t cell = h2::g<uint32_t>(0x006643D8);
                    bool skip = false;
                    if ((fl & 0x20) != 0 && a == h2::rdp(h2::rdp(h2::gp(cell), 0x98), 0xAD8)) skip = true;
                    else if (h2::rd<uint8_t>(self, 0x1209) != 0) skip = true;
                    else if ((fl & 4) == 0 && a != h2::rdp(h2::rdp(h2::gp(cell), 0x98), 0xAD8)) skip = true;
                    if (!skip) {
                        bool heard = (X == a);
                        if (!heard && (fl & 1) != 0) {
                            uint32_t v = h2::rd<uint32_t>(obj, 0x2C);
                            if (v != 0 && v != 0x80000000u) {
                                uint8_t* p = o + v * 8 + 0x85A;
                                while (p != nullptr) {
                                    const uint32_t pref = h2::rd<uint32_t>(p, 0);
                                    void* const eng = h2::rdp(h2::gp(cell), 0x98);
                                    void* const e2 = h2::callThis<void*>(h2::g<uint32_t>(0x006643E4), eng, pref);
                                    if (e2 != nullptr && e2 == a) { heard = true; break; }
                                    v = h2::rd<uint32_t>(p, 4);
                                    if (v == 0 || v == 0x80000000u) break;
                                    p = o + v * 8 + 0x85A;
                                    if (p == nullptr) break;
                                    cell = h2::g<uint32_t>(0x006643D8);
                                }
                            }
                        }
                        if (heard) {
                            Push005f5420(obj, 0);
                        } else {
                            f.cnt = 0;
                            f.l4c = 0;
                            const uint32_t a87 = h2::rd<uint32_t>(a, 0x87);
                            const uint32_t x87 = h2::rd<uint32_t>(X, 0x87);
                            const uint8_t ok = static_cast<uint8_t>(h2::callThis<uint32_t>(0x005F5E70, self, x87, a87, static_cast<void*>(&f.cnt),
                                static_cast<void*>(&f.tmp), static_cast<void*>(&f.l4c), static_cast<void*>(f.l40)));
                            if (ok == 0) {
                                done = false;
                            } else {
                                if (h2::vcall<uint32_t>(X, 203) != 0) {
                                    const int32_t k = f.cnt;
                                    const uint32_t v2 = h2::vcall<uint32_t>(X, 203);
                                    int32_t m = f.cnt;
                                    f.tmp.e[k].a = v2;
                                    f.tmp.e[k].b = 2u;
                                    f.tmp.dw[m] = 0;
                                    ++m;
                                    f.cnt = m;
                                }
                                const int32_t cnt = f.cnt;
                                f.tmp.cnt = cnt;
                                int32_t idx = n;
                                int32_t found = -1;
                                for (int32_t i = 0; i < n; ++i)
                                    if (cnt == f.R[i].cnt && SameIds005f5420(f.tmp.dw, f.R[i].dw, cnt)) { found = i; break; }
                                if (found != -1) {
                                    idx = found;
                                } else {
                                    const int32_t ns = h2::rd<int32_t>(self, 0xC5);
                                    int32_t sfound = -1;
                                    for (int32_t i = 0; i < ns; ++i) {
                                        const uint8_t* const srec = me + 0xC9 + 0x89 * i;
                                        if (cnt == h2::rd<int32_t>(srec, 0x25) && SameIds005f5420(f.tmp.dw, srec + 5, cnt)) { sfound = i; break; }
                                    }
                                    uint8_t isNew = 1;
                                    if (sfound != -1) { f.tmp.id = static_cast<uint32_t>(sfound); isNew = 0; }
                                    Rec005f5420& d = f.R[n];
                                    d.id = f.tmp.id;
                                    f.tmp.flag = isNew;
                                    d.cnt = cnt;
                                    d.flag = isNew;
                                    for (int32_t k = 0; k < cnt; ++k) {
                                        d.e[k].a = f.tmp.e[k].a;
                                        d.e[k].b = f.tmp.e[k].b;
                                        d.e[k].c = f.tmp.e[k].c;
                                        d.dw[k] = f.tmp.dw[k];
                                    }
                                    ++n;
                                }
                                Push005f5420(obj, static_cast<uint32_t>(idx));
                            }
                        }
                    }
                }
            }
            if (done) {
                h2::vcall<uint32_t>(c, 1, cur);
                h2::vcall<uint32_t>(b, 17, static_cast<void*>(f.it));
            }
            cur = h2::vcall<uint32_t>(b, 20, static_cast<void*>(f.it));
        }
    }

    void* const sub = me + 0x19;                                        // embedded object (vtable pointer at this+0x19)
    h2::vcall<uint32_t>(sub, 3);
    if (h2::rd<int32_t>(self, 0xC5) > 0) {
        int32_t j = 0;
        do {
            const uint8_t* const srec = me + 0xC9 + 0x89 * j;
            bool found = false;
            if (n > 0) {
                const int32_t scnt = h2::rd<int32_t>(srec, 0x25);
                for (int32_t i = 0; i < n; ++i)
                    if (scnt == f.R[i].cnt && SameIds005f5420(f.R[i].dw, srec + 5, scnt)) { found = true; break; }
            }
            if (!found) h2::vcall<uint32_t>(sub, 1, j);
            ++j;
        } while (j < h2::rd<int32_t>(self, 0xC5));
    }

    if (n > 0) {
        for (int32_t i = 0; i < n; ++i) {
            const Rec005f5420& s = f.R[i];
            uint8_t* const d = me + 0xC9 + 0x89 * i;
            const int32_t cnt = s.cnt;
            h2::wr<int32_t>(d, 0x25, cnt);
            h2::wr<uint8_t>(d, 0, s.flag);
            h2::wr<uint32_t>(d, 1, s.id);
            for (int32_t k = 0; k < cnt; ++k) {
                h2::wr<uint32_t>(d, 0x29 + 12 * k, s.e[k].a);
                h2::wr<uint32_t>(d, 0x2D + 12 * k, s.e[k].b);
                h2::wr<uint32_t>(d, 0x31 + 12 * k, s.e[k].c);
                h2::wr<int32_t>(d, 5 + 4 * k, s.dw[k]);
            }
        }
        h2::wr<int32_t>(self, 0xC5, n);
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    }
    h2::wr<int32_t>(self, 0xC5, n);
    return static_cast<uint32_t>(n);
}

} // namespace h2::impl
