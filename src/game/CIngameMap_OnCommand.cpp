// CIngameMap_OnCommand -- 0x005416B0 -- CIngameMap::OnCommand(unsigned int cmd) (hitman2/gui/ingamemap.cpp): the in-game map's command handler.
//
//   bool __thiscall CIngameMap_OnCommand(CIngameMap* this, uint32_t cmd);   // RET 4; returns AL = 0 on every path (bits 8..31 of EAX are left over: compare AL only)
//
//   byte [this+0x2EE] &= 0xBF
//   switch (cmd)                                           (jump table: index byte table 0x00541A4C, dword table 0x00541A38: jump table -> switch)
//   case 1:   InitMapButtons (0x00542100, thiscall RET 0)
//             a = GeomRefToPtr(db, [this+0xA2]) ; b = GeomRefToPtr(db, [this+0xA6]) ; a.vf48(1) ; b.vf48(0)
//             walk the REFTAB at this+0xBA (slot 18 RunInit(&run), slot 20 RunNxtRef(&run), stop when run[0] == 0), i = 0, first = true:
//               btn = GeomRefToPtr(db, ref)
//               if (i < tab18E.vf5()) { btn.vf48(0) ; btn.vf175() ;
//                   if (first && i < tab18E.vf5() && (uint8_t)btn.vf115(0x80100032)) { this.vf33().vf180(btn) ; first = false } }
//               else { btn.vf48(1) ; btn.vf176() }
//               ++i
//             g = GeomRefToPtr(db, [this+0xB2]) ; if (g) g.vf48(1) ; byte [this+0x2EE] |= 1
//   case 2:   PlaySound (0x0053F760, thiscall RET 4)([this+0x17A])
//             if ((byte [this+0x2EE] & 2) && [this+0x2F7]) { SetCurrentMap (0x005423B0, thiscall RET 8)([this+0x2F7], 0) ; [this+0x2F7] = 0 }
//             else { [this+0x2F7] = [this+0x2F3] ; SetCurrentMap(this+0x166, 1) }
//   case 4:   this.vf33().vf185()
//   case 101..111: a.vf48(0) ; b.vf48(1) ; every button ref of the REFTAB at this+0xBA: GeomRefToPtr(db, ref).vf48(1)
//             walk the REFTAB at this+0x18E with slot 18 / slot 21 (RunNxtRefPtr, returns the group or 0): the first group with [g+0xC] == cmd - 0x65 -> SetCurrentMap(g, 0)
//             byte [this+0x2EE] &= 0xFE ; g = GeomRefToPtr(db, [this+0xB2]) ; if (g) g.vf48(0)
//   default (0, 3, > 111): nothing
//   db = [[g_pSysInterface]+0x98], re-read before every GeomRefToPtr (0x00424330, thiscall RET 4) as the original does.
//
// Slots: the two tables at this+0xBA / this+0x18E are embedded REFTABs (REFTAB32 vtable 0x0063B438: slot 5 Count RET 0, 18 / 20 / 21 RET 4; the run is the original's
// 12-byte frame cell [esp+0x14]); the buttons are ZBUTTON-family controls (vtable 0x00650000: slot 48 RET 4, 115 RET 4, 175 / 176 RET 0); this.vf33 (0x0043D140, RET 0) returns the
// ZWINDOWS object (vtable 0x0064FC00: slot 180 RET 4, slot 185 RET 0). The mixed-pop candidates of slots 175 / 176 / 180 are settled by the original's frame: after 0x005417BB /
// 0x005417CF it reads [esp+0x10] / [esp+0x24] at the unchanged depth (pops 0), after 0x0054180C it writes [esp+0x24] (pops exactly the pushed dword).
// The original keeps `first` in its own argument slot ([esp+0x24], writes own arg slot, RET 4: callee pops); here it is a local.
// pad 0x0054177A (6 bytes, lea ebx,[ebx], executed once on entering the first loop) is not reproduced.
// Verified in the function lab (tests/lab/CIngameMap_OnCommand.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* CIMOC_Geom(uint32_t ref) {
    void* const db = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<void*>(0x00424330, db, ref);
}
} // namespace

bool __fastcall CIngameMap_OnCommand(void* self, void* /*edx*/, uint32_t cmd) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    h2::wr<uint8_t>(self, 0x2EE, (uint8_t)(h2::rd<uint8_t>(self, 0x2EE) & 0xBFu));
    uint32_t run[3];                                   // the original's [esp+0x14] cell (12 bytes up to the saved registers)
    switch (cmd) {
    case 1: {
        h2::callThis<void>(0x00542100, self);
        void* const a = CIMOC_Geom(h2::rd<uint32_t>(self, 0xA2));
        void* const b = CIMOC_Geom(h2::rd<uint32_t>(self, 0xA6));
        h2::vcall<void>(a, 48, 1u);
        h2::vcall<void>(b, 48, 0u);
        void* const tab = s + 0xBA;
        int32_t i = 0;
        bool first = true;
        if (tab != nullptr) {
            h2::vcall<uint32_t>(tab, 18, run);
            uint32_t ref = h2::vcall<uint32_t>(tab, 20, run);
            while (run[0] != 0) {
                void* const btn = CIMOC_Geom(ref);
                void* const cnt = s + 0x18E;
                if (i < h2::vcall<int32_t>(cnt, 5)) {
                    h2::vcall<void>(btn, 48, 0u);
                    h2::vcall<void>(btn, 175);
                    if (first && i < h2::vcall<int32_t>(cnt, 5) && (uint8_t)h2::vcall<uint32_t>(btn, 115, 0x80100032u) != 0) {
                        void* const w = h2::vcall<void*>(self, 33);
                        h2::vcall<void>(w, 180, btn);
                        first = false;
                    }
                } else {
                    h2::vcall<void>(btn, 48, 1u);
                    h2::vcall<void>(btn, 176);
                }
                ++i;
                ref = h2::vcall<uint32_t>(tab, 20, run);
            }
        }
        void* const g = CIMOC_Geom(h2::rd<uint32_t>(self, 0xB2));
        if (g != nullptr) h2::vcall<void>(g, 48, 1u);
        h2::wr<uint8_t>(self, 0x2EE, (uint8_t)(h2::rd<uint8_t>(self, 0x2EE) | 1u));
        return false;
    }
    case 2: {
        h2::callThis<void>(0x0053F760, self, h2::rd<uint32_t>(self, 0x17A));
        if ((h2::rd<uint8_t>(self, 0x2EE) & 2u) != 0) {
            const uint32_t cur = h2::rd<uint32_t>(self, 0x2F7);
            if (cur != 0) {
                h2::callThis<void>(0x005423B0, self, cur, 0u);
                h2::wr<uint32_t>(self, 0x2F7, 0u);
                return false;
            }
        }
        h2::wr<uint32_t>(self, 0x2F7, h2::rd<uint32_t>(self, 0x2F3));
        h2::callThis<void>(0x005423B0, self, s + 0x166, 1u);
        return false;
    }
    case 4: {
        void* const w = h2::vcall<void*>(self, 33);
        h2::vcall<void>(w, 185);
        return false;
    }
    case 101: case 102: case 103: case 104: case 105: case 106:
    case 107: case 108: case 109: case 110: case 111: {
        void* const a = CIMOC_Geom(h2::rd<uint32_t>(self, 0xA2));
        void* const b = CIMOC_Geom(h2::rd<uint32_t>(self, 0xA6));
        h2::vcall<void>(a, 48, 0u);
        h2::vcall<void>(b, 48, 1u);
        void* const tab = s + 0xBA;
        if (tab != nullptr) {
            h2::vcall<uint32_t>(tab, 18, run);
            uint32_t ref = h2::vcall<uint32_t>(tab, 20, run);
            while (run[0] != 0) {
                h2::vcall<void>(CIMOC_Geom(ref), 48, 1u);
                ref = h2::vcall<uint32_t>(tab, 20, run);
            }
        }
        void* const lst = s + 0x18E;
        if (lst != nullptr) {
            h2::vcall<uint32_t>(lst, 18, run);
            const uint32_t want = cmd - 0x65u;
            for (uint8_t* grp = h2::vcall<uint8_t*>(lst, 21, run); grp != nullptr; grp = h2::vcall<uint8_t*>(lst, 21, run)) {
                if (h2::rd<uint32_t>(grp, 0xC) == want) {
                    h2::callThis<void>(0x005423B0, self, grp, 0u);
                    break;
                }
            }
        }
        h2::wr<uint8_t>(self, 0x2EE, (uint8_t)(h2::rd<uint8_t>(self, 0x2EE) & 0xFEu));
        void* const g = CIMOC_Geom(h2::rd<uint32_t>(self, 0xB2));
        if (g != nullptr) h2::vcall<void>(g, 48, 0u);
        return false;
    }
    default:
        return false;
    }
}

} // namespace h2::impl
