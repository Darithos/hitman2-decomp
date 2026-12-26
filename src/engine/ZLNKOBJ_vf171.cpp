// ZLNKOBJ::vf171 -- 0x0047E9C0 -- rebuilds the object's 24-byte-record array (this+0x1C, count this+0x20) from a new description object `a1` (a1+8 is a resource whose +0x68 is an id), keeps the
// old records where they map onto new ones, and fixes up the node counters of the list this+0x18.
//
//   uint32_t __thiscall ZLNKOBJ_vf171(ZLNKOBJ* this, void* a1);    // RET 4
//
// EAX AT THE RET: the loop at the end ends when vcall(list, 21, &it) returns 0, so EAX = 0 on that path; when the OLD list pointer (this+0x18 at entry) is null the function returns right after
// the free call 0x004029D0 and EAX = the EAX that cdecl callee leaves (its first instruction loads EAX, so it is never the caller's EAX).
// Flow (S = [[g_pSysInterface]+0x18A0]; L = [S+0x18], the lookup object):
//   A = vcall(L,40, [[this+8]+0x68]);  old1c=this[0x1C]; old6c=this[0x6C]; old18=this[0x18]; this[0x1C]=this[0x18]=this[0x6C]=0; vcall(this,129); this[0x6C]=old6c;
//   id = [[a1+8]+0x68];  n = vcall(L,34,id); this[0x20]=n; p = cdecl 0x4DFA10(n*24); this[0x1C]=p; memset(p,0, this[0x20]*24);
//   B = vcall(L,40,id); C = vcall(L,39,id); D = vcall(L,37,id); vt = this[0]; E = vcall(L,39,id); vt[154](this, D, E);   (g_pSysInterface and its chain are re-read before every one of these calls)
//   for i in 0..this[0x20]: idx = byte[C+0x2E+0x30*i]; a = byte[A+idx]; if (a != 0xFF) copy 24 bytes old1c[a*24] -> this[0x1C][byte[B+idx]*24]
//   0x5BAA20([this+8], id); 0x6136E0([this+0x6C], this); fr = cdecl 0x4029D0(old1c); if (!old18) return fr;
//   this[0x18]=old18; vcall(old18,18,&it[3]); while ((e = vcall(this[0x18],21,&it)) != 0) { node = e+4; if ((int)node[0x44] >= 0) { node[0x44]=0; for each record r (24 bytes): if (r[0x14]==node && (r[4]&1)) ++node[0x44]; } }
// The iterator buffer `it` is 12 bytes (the original's frame room, [esp+0x20..0x2C)). The MSVC frame spill of C overwrites the argument slot of the original; here it is a local.
// Results of the virtual calls (slots 40/34/39/37/18/21 of the lookup object / list object, any class) are used as returned; not individually audited for partial-EAX writes.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf171.cpp).
#include <cstdint>
#include <cstring>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

static inline const void* ZL171_Look() {   // [[g_pSysInterface]+0x18A0]+0x18
    return h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
}
static inline const void* ZL171_P(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
static inline uint32_t ZL171_U(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

uint32_t __fastcall ZLNKOBJ_vf171(void* self, void* /*edx*/, uint32_t a1) {
    const void* const sysp = h2::gp(0x006A8C64);
    const void* const s1 = h2::rdp(sysp, 0x18A0);
    const uint32_t v68 = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
    const uint32_t A = h2::vcall<uint32_t>(h2::rdp(s1, 0x18), 40, v68);
    const uint32_t old1c = h2::rd<uint32_t>(self, 0x1C);
    const uint32_t old6c = h2::rd<uint32_t>(self, 0x6C);
    const uint32_t old18 = h2::rd<uint32_t>(self, 0x18);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x6C, 0u);
    h2::vcall<uint32_t>(self, 129);
    h2::wr<uint32_t>(self, 0x6C, old6c);

    const void* const a18 = h2::rdp(ZL171_P(a1), 0x08);
    const void* const sysp2 = h2::gp(0x006A8C64);
    const void* const s2 = h2::rdp(sysp2, 0x18A0);
    const uint32_t id = h2::rd<uint32_t>(a18, 0x68);
    const uint32_t n = h2::vcall<uint32_t>(h2::rdp(s2, 0x18), 34, id);
    h2::wr<uint32_t>(self, 0x20, n);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, n * 24u);
    const uint32_t sz = h2::rd<uint32_t>(self, 0x20) * 24u;
    h2::wr<uint32_t>(self, 0x1C, p);
    std::memset(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, sz);

    const uint32_t B = h2::vcall<uint32_t>(ZL171_Look(), 40, id);
    const uint32_t C = h2::vcall<uint32_t>(ZL171_Look(), 39, id);
    const uint32_t D = h2::vcall<uint32_t>(ZL171_Look(), 37, id);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
    const uint32_t E = h2::vcall<uint32_t>(ZL171_Look(), 39, id);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t)>(vt[154])(self, D, E);

    uint32_t n2 = h2::rd<uint32_t>(self, 0x20);
    if (n2 != 0u) {
        uint32_t rec = C + 0x2Eu;
        uint32_t i = 0;
        do {
            const uint32_t idx = h2::rd<uint8_t>(ZL171_P(rec), 0);
            const uint32_t a = h2::rd<uint8_t>(ZL171_P(A), idx);
            if (a != 0xFFu) {
                const uint32_t b = h2::rd<uint8_t>(ZL171_P(B), idx);
                const uint32_t src = old1c + a * 24u;
                const uint32_t dst = h2::rd<uint32_t>(self, 0x1C) + b * 24u;
                for (uint32_t k = 0; k < 6; ++k)
                    h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), 4 * k, h2::rd<uint32_t>(ZL171_P(src), 4 * k));
            }
            n2 = h2::rd<uint32_t>(self, 0x20);
            rec += 0x30u;
            ++i;
        } while (i != n2);
    }
    h2::callThis<uint32_t>(0x005BAA20, h2::rdp(self, 0x08), id);
    h2::callThis<uint32_t>(0x006136E0, h2::rdp(self, 0x6C), ZL171_U(self));
    const uint32_t fr = h2::callCdecl<uint32_t>(0x004029D0, old1c);
    if (old18 == 0u) return fr;

    h2::wr<uint32_t>(self, 0x18, old18);
    uint32_t it[3] = {0, 0, 0};
    h2::vcall<uint32_t>(ZL171_P(old18), 18, ZL171_U(it));
    uint32_t e = h2::vcall<uint32_t>(h2::rdp(self, 0x18), 21, ZL171_U(it));
    while (e != 0u) {
        uint8_t* const node = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(e + 4u));
        if (static_cast<int32_t>(h2::rd<uint32_t>(node, 0x44)) >= 0) {
            h2::wr<uint32_t>(node, 0x44, 0u);
            uint32_t m = h2::rd<uint32_t>(self, 0x20);
            if (m != 0u) {
                uint32_t i = 0, off = 0;
                do {
                    const uint32_t r = h2::rd<uint32_t>(self, 0x1C) + off;
                    if (h2::rd<uint32_t>(ZL171_P(r), 0x14) == ZL171_U(node) && (h2::rd<uint8_t>(ZL171_P(r), 4) & 1u) != 0u)
                        h2::wr<uint32_t>(node, 0x44, h2::rd<uint32_t>(node, 0x44) + 1u);
                    m = h2::rd<uint32_t>(self, 0x20);
                    ++i;
                    off += 0x18u;
                } while (i != m);
            }
        }
        e = h2::vcall<uint32_t>(h2::rdp(self, 0x18), 21, ZL171_U(it));
    }
    return 0u;
}

} // namespace h2::impl
