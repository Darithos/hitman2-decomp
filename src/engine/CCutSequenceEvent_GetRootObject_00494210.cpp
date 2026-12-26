// CCutSequenceEvent_GetRootObject_00494210 -- 0x00494210 -- CCutSequenceEvent::GetRootObject(REFTAB* t1, REFTAB* t2, const char* name) (cutsequence.cpp; vtable slot 36 of the
// CCutSequenceEvent family, no direct caller): find the geometry named `name` in two reference tables and then in the table of the event's sequence, and climb from it to
// the root object.
//
//   ZBaseGeom* __thiscall CCutSequenceEvent::GetRootObject(REFTAB* t1, REFTAB* t2, const char* name);   // RET 12; EAX = the found object, its ancestor, or 0 (all of EAX)
//
//   found = 0;
//   scan(t, check):  t->vf18(&it); ref = t->vf20(&it);                              // RunInitNxtRef / RunNxtRef (slots 0x48/4, 0x50/4; one stack arg each); `it` = a 12-byte iterator
//                    while (it.first != 0) {                                        // the first dword of the iterator
//                        g = 0x00424320([g_pSysInterface+0x98], ref);              // GeomRefToBasePtr (`mov ecx,[ecx+4] ; jmp 0x00428400`, RET 4)
//                        if (g) { s = [[g+0x54]+4]; if (!s) s = 0x00684A94 "<NONAME>";
//                                 if (0x00619070(name, s) == 0 && check(g)) found = g; }   // strcasecmp (__cdecl)
//                        ref = t->vf20(&it); }
//   if (t1) scan(t1, always);                         if found goto root;
//   if (t2) scan(t2, bit 10 of [g+0x3C] clear);      if found goto root;
//   o = [this+0x76]; if (o && [o+0x18]) scan([o+0x18] (re-read from this for every vf20 call), bit 10 clear);
//   if (!found) return 0;
//   root: if (!found->0x005BDB40(0x100001)) return found;                          // IsDerivedFrom (RET 4, only AL tested)
//         p = [[found+0x54]+0x54];
//         while (0x004347F0(p)) {                                                   // ForNotGroupsCheck (__thiscall, no stack arg)
//             if (p->0x005BDB40(0x200027)) return p;
//             p = p->0x005BB070(); }                                               // GetPrev
//         return found;
//
// Iterators: the original's frame holds the three 12-byte iterators (sub esp,0x24, at +0, +0xC, +0x18); ours has the same three. pad 004943E9 (7 bytes `lea esp,[esp]`, executed:
// the fall-through into the GetPrev loop) is not reproduced. g_pSysInterface 0x006A8C64 is read once per looked-up reference. Receivers: t1 / t2 / [o+0x18] are REFTAB-family
// tables (slots 18 / 20 pop 4; the stack offsets after the calls confirm one pop each). Verified in the function lab (tests/lab/CCutSequenceEvent_GetRootObject_00494210.cpp).
// Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// One name lookup: EAX of the original's loop body. Returns g when it is a match for `name` (and passes the bit-10 test when `flagCheck`), else nullptr.
void* CCSE_GRO_Match(uint32_t ref, const char* name, bool flagCheck) {
    void* const g = h2::callThis<void*>(0x00424320, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (g == nullptr) return nullptr;
    uint32_t s = h2::rd<uint32_t>(h2::rdp(g, 0x54), 0x4);
    if (s == 0u) s = 0x00684A94u;                                            // "<NONAME>"
    if (h2::callCdecl<int>(0x00619070, name, s) != 0) return nullptr;
    if (flagCheck && ((h2::rd<uint32_t>(g, 0x3C) >> 10) & 1u) != 0u) return nullptr;
    return g;
}
} // namespace

void* __fastcall CCutSequenceEvent_GetRootObject_00494210(void* self, void* /*edx*/, void* t1, void* t2, const char* name) {
    uint32_t it1[3], it2[3], it3[3];                                         // the original's 0x24-byte frame: three 12-byte iterators
    void* found = nullptr;

    if (t1 != nullptr) {
        h2::vcall<uint32_t>(t1, 18, it1);
        uint32_t ref = h2::vcall<uint32_t>(t1, 20, it1);
        while (it1[0] != 0u) {
            if (void* g = CCSE_GRO_Match(ref, name, false)) found = g;
            ref = h2::vcall<uint32_t>(t1, 20, it1);
        }
    }
    if (found == nullptr && t2 != nullptr) {
        h2::vcall<uint32_t>(t2, 18, it2);
        uint32_t ref = h2::vcall<uint32_t>(t2, 20, it2);
        while (it2[0] != 0u) {
            if (void* g = CCSE_GRO_Match(ref, name, true)) found = g;
            ref = h2::vcall<uint32_t>(t2, 20, it2);
        }
    }
    if (found == nullptr) {
        const void* const o = h2::rdp(self, 0x76);
        const void* const t3 = (o != nullptr) ? h2::rdp(o, 0x18) : nullptr;
        if (t3 != nullptr) {
            h2::vcall<uint32_t>(t3, 18, it3);
            uint32_t ref = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x76), 0x18), 20, it3);
            while (it3[0] != 0u) {
                if (void* g = CCSE_GRO_Match(ref, name, true)) found = g;
                ref = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x76), 0x18), 20, it3);
            }
        }
        if (found == nullptr) return nullptr;
    }

    if ((h2::callThis<uint32_t>(0x005BDB40, found, 0x100001u) & 0xFFu) == 0u) return found;
    void* p = h2::rdp(h2::rdp(found, 0x54), 0x54);
    while (h2::callThis<uint32_t>(0x004347F0, p) != 0u) {
        if ((h2::callThis<uint32_t>(0x005BDB40, p, 0x200027u) & 0xFFu) != 0u) return p;
        p = h2::callThis<void*>(0x005BB070, p);
    }
    return found;
}

} // namespace h2::impl
