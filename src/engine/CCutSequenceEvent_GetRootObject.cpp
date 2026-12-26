// CCutSequenceEvent_GetRootObject -- 0x00493FA0 -- CCutSequenceEvent::GetRootObject(REFTAB* t, uint32_t ref) (cutsequence.cpp; vtable slot 37 of the CCutSequenceEvent family, no
// direct caller): resolve a geometry reference, preferring an entry of the table t that names the same object (or the object's parent), check it against the sequence's
// own table by name, and climb from it to the root object.
//
//   ZBaseGeom* __thiscall CCutSequenceEvent::GetRootObject(REFTAB* t, uint32_t ref);     // RET 8; EAX = the found object, its ancestor, or 0 (all of EAX)
//
//   eng = [g_pSysInterface+0x98] (re-read for every engine call)
//   found = 0;
//   if (t) { t->vf18(&itB);                                                    // RunInitNxtRef (slot 0x48/4, 1 arg)
//            for (e = t->vf21(&itB); e; e = t->vf21(&itB))                     // RunNxtRefPtr (slot 0x54/4, 1 arg): a pointer to the entry, 0 at the end
//                if (ref == [e+0xC] && (found = eng->0x00424320([e]))) break; }          // GeomRefToBasePtr (RET 4)
//   g2 = eng->0x00424320(ref);
//   if (!found) {
//       if (g2 && t) { parent = [g2+0x50]; t->vf18(&itC); hit = 0;            // the original keeps `parent` in its own first argument slot (writes own arg slot)
//                      for (e = t->vf21(&itC); e; e = t->vf21(&itC))
//                          if (eng->0x00424300(parent) == [e+0xC] && (hit = [eng->0x00424330([e]) + 0x50])) break;   // GeomPtrToRef / GeomRefToPtr (RET 4)
//                      found = hit ? hit : g2; }
//       else found = g2;
//   }
//   o = [this+0x76];
//   if (o) { if (!found) return 0;
//            if (bit 10 of [found+0x3C] set && (t3 = [o+0x18])) {
//                t3->vf18(&itA); r = [[this+0x76]+0x18]->vf20(&itA);           // RunNxtRef (slot 0x50/4); `this+0x76` re-read for every vf20
//                while (itA.first != 0) {
//                    g = eng->0x00424320(r);
//                    if (g && strcasecmp(name(found), name(g)) == 0) { found = g; break; }       // 0x00619070 (__cdecl); name(x) = [[x+0x54]+4] or 0x00684A94 "<NONAME>"
//                    if (found->0x005BDB40(0x200006)) {                                         // IsDerivedFrom (RET 4, AL)
//                        s = name(g); pg = found->0x005BDA20();                                 // ParentGroup (no stack arg)
//                        if (strcasecmp([pg+4] or "<NONAME>", s) == 0) { found = g; break; } }
//                    r = [[this+0x76]+0x18]->vf20(&itA); } } }
//   if (!found || !found->0x005BDB40(0x100001)) return found;
//   p = [[found+0x54]+0x54];
//   while (0x004347F0(p)) { if (p->0x005BDB40(0x200027)) return p; p = p->0x005BB070(); }
//   return found;
//
// The original dereferences g == 0 when IsDerivedFrom(found, 0x200006) is true after a null lookup (`mov eax,[ebp+0x54]` with EBP = 0): ours does the same (page 0 fault).
// Iterators: the original's frame is a saved `this` + three 12-byte iterators (sub esp,0x28); ours has the three iterators. pad 0049404F (1 byte nop), 004940FD (3 bytes
// lea ecx,[ecx]) and 004941CD (3 bytes lea ecx,[ecx]), all executed fall-throughs, are not reproduced. g_pSysInterface 0x006A8C64 is read once per engine call.
// Verified in the function lab (tests/lab/CCutSequenceEvent_GetRootObject.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline const void* CCSE_GR_Eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
inline uint32_t CCSE_GR_Name(const void* g) {
    const uint32_t s = h2::rd<uint32_t>(h2::rdp(g, 0x54), 0x4);
    return s != 0u ? s : 0x00684A94u;                                        // "<NONAME>"
}
} // namespace

void* __fastcall CCutSequenceEvent_GetRootObject(void* self, void* /*edx*/, void* t, uint32_t ref) {
    uint32_t itA[3], itB[3], itC[3];                                         // the original's three 12-byte iterators
    void* found = nullptr;

    if (t != nullptr) {
        h2::vcall<uint32_t>(t, 18, itB);
        for (const void* e = h2::vcall<void*>(t, 21, itB); e != nullptr; e = h2::vcall<void*>(t, 21, itB)) {
            if (ref == h2::rd<uint32_t>(e, 0xC)) {
                found = h2::callThis<void*>(0x00424320, CCSE_GR_Eng(), h2::rd<uint32_t>(e, 0x0));
                if (found != nullptr) break;
            }
        }
    }
    void* const g2 = h2::callThis<void*>(0x00424320, CCSE_GR_Eng(), ref);
    if (found == nullptr) {
        found = g2;
        if (g2 != nullptr) {
            const uint32_t parent = h2::rd<uint32_t>(g2, 0x50);
            if (t != nullptr) {
                h2::vcall<uint32_t>(t, 18, itC);
                void* hit = nullptr;
                for (const void* e = h2::vcall<void*>(t, 21, itC); e != nullptr; e = h2::vcall<void*>(t, 21, itC)) {
                    if (h2::callThis<uint32_t>(0x00424300, CCSE_GR_Eng(), parent) == h2::rd<uint32_t>(e, 0xC)) {
                        hit = h2::rdp(h2::callThis<void*>(0x00424330, CCSE_GR_Eng(), h2::rd<uint32_t>(e, 0x0)), 0x50);
                        if (hit != nullptr) break;
                    }
                }
                if (hit != nullptr) found = hit;
            }
        }
    }

    const void* const o = h2::rdp(self, 0x76);
    if (o != nullptr) {
        if (found == nullptr) return nullptr;
        if (((h2::rd<uint32_t>(found, 0x3C) >> 10) & 1u) != 0u) {
            const void* const t3 = h2::rdp(o, 0x18);
            if (t3 != nullptr) {
                h2::vcall<uint32_t>(t3, 18, itA);
                uint32_t r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x76), 0x18), 20, itA);
                while (itA[0] != 0u) {
                    void* const g = h2::callThis<void*>(0x00424320, CCSE_GR_Eng(), r);
                    if (g != nullptr) {
                        const uint32_t sg = CCSE_GR_Name(g);
                        if (h2::callCdecl<int>(0x00619070, CCSE_GR_Name(found), sg) == 0) { found = g; break; }
                    }
                    if ((h2::callThis<uint32_t>(0x005BDB40, found, 0x200006u) & 0xFFu) != 0u) {
                        const uint32_t sg = CCSE_GR_Name(g);
                        const void* const pg = h2::callThis<void*>(0x005BDA20, found);
                        uint32_t sp = h2::rd<uint32_t>(pg, 0x4);
                        if (sp == 0u) sp = 0x00684A94u;
                        if (h2::callCdecl<int>(0x00619070, sp, sg) == 0) { found = g; break; }
                    }
                    r = h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x76), 0x18), 20, itA);
                }
            }
        }
    }

    if (found == nullptr) return nullptr;
    if ((h2::callThis<uint32_t>(0x005BDB40, found, 0x100001u) & 0xFFu) == 0u) return found;
    void* p = h2::rdp(h2::rdp(found, 0x54), 0x54);
    while (h2::callThis<uint32_t>(0x004347F0, p) != 0u) {
        if ((h2::callThis<uint32_t>(0x005BDB40, p, 0x200027u) & 0xFFu) != 0u) return p;
        p = h2::callThis<void*>(0x005BB070, p);
    }
    return found;
}

} // namespace h2::impl
