// FUN_005bdef0 -- 0x005BDEF0 -- zbasegeom.cpp: release the record this geom's id (word this+0x5C) names: while the record holds geoms, take its first geom g, and when g is
// also listed in the (re-looked-up) record, run 0x005BA8E0(g) on the record and g->vf210(this); then 0x005BAD80(this, g) (which removes g: the loop ends when the record's count
// byte becomes 0); finally tab->vf21(record) and this->id = 0.
//
//   uint32_t __thiscall FUN_005bdef0(void* this);       // no stack argument, plain RET (thiscall without arguments: ECX read first, no caller pops)
//
//   tab = [[[*0x006643D8]+0x98]+4]                       // [0x006643D8] is an .rdata cell holding 0x006A8C64 (&g_pSysInterface): sys = [cell], engine = [sys+0x98], tab = [engine+4]
//   id = word this[0x5C];  if (!id) return 0;
//   rec = tab->vf23(id);  if (!rec) return 0;          // +0x5C, one argument (the zero-extended id)
//   while (byte rec[0x1C]) {                            // the do/while of the original (the first test is the `test al,al ; jz` before it)
//       g = rec[0];                                     // (`jbe` to `xor esi,esi` is dead: its flags come from a `test al,al` with AL != 0)
//       if ((id = this[0x5C]) && tab->vf23(id)) {
//           r = (id = this[0x5C]) ? tab->vf23(id) : 0;  n = byte r[0x1C];
//           for (i = 0; i < n; ++i) if (r[i] == g) {    // dword array at r+0
//               r2 = (id = this[0x5C]) ? tab->vf23(id) : 0;
//               0x005BA8E0(r2, g);                       // __thiscall, RET 4
//               g->vf210(this);                          // +0x348, one argument
//               break;
//           }
//       }
//       0x005BAD80(this, g);                             // __thiscall, RET 4
//   }
//   r = tab->vf21(rec);  word this[0x5C] = 0;  return r;  // +0x54, one argument
//
// EAX AT THE RET: 0 (id 0: `xor eax,eax ; mov ax,..`; or the first vf23 returned 0), else the vf21 result. Callee-EAX rule: the vf21 receiver is a run-time object (tab), so it is called
// through a naked preload thunk entering it with the original's EAX (the engine pointer, `mov eax,[edx+0x98]`).
// Every chain read of tab (cell, sys, engine, tab) is redone before each virtual call, as the original does (5 times). Mock pop counts: vf23 / vf21 / vf210 one dword each (the original
// balances its own push esi / pop esi, pop edi / pop ebx only with these: slot 210 at 0x005BDFD1 is a receiver-family candidate (ZItemWeapon pops 0 / ZItemContainer pops 1); a pop-0
// receiver would leave the pushed EDI on the original's stack and its `pop esi ; pop edi ; pop ebx ; ret` would return into this's saved EBX, so only pop-1 receivers can reach the site).
// Verified in the function lab (tests/lab/FUN_005bdef0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
inline void* F5bdef0_P(uint32_t v) { return (void*)(uintptr_t)v; }
// the table object [[[*0x006643D8]+0x98]+4]; also hands back the engine pointer (the original's EAX before the vf21 call)
inline void* F5bdef0_Tab(void** engineOut) {
    const uint32_t cell = h2::g<uint32_t>(0x006643D8);
    void* const sys = h2::rdp(F5bdef0_P(cell), 0);
    void* const engine = h2::rdp(sys, 0x98);
    if (engineOut) *engineOut = engine;
    return h2::rdp(engine, 4);
}
// __stdcall(tab, eaxIn, rec): ECX = tab, EAX = eaxIn, call tab->vf21(rec) (+0x54, callee pops its argument); returns the EAX the callee leaves.
__declspec(naked) uint32_t __stdcall F5bdef0_Vf21(void* /*tab*/, void* /*eaxIn*/, void* /*rec*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 54h]
        ret  12
    }
}
inline void* F5bdef0_Lookup(void* self) {                // id ? tab->vf23(id) : 0 (id re-read; the chain re-read only when id != 0)
    const uint32_t id = h2::rd<uint16_t>(self, 0x5C);
    if (id == 0) return nullptr;
    return F5bdef0_P(h2::vcall<uint32_t>(F5bdef0_Tab(nullptr), 23, id));
}
} // namespace

uint32_t __fastcall FUN_005bdef0(void* self, void* /*edx*/) {
    const uint32_t id0 = h2::rd<uint16_t>(self, 0x5C);
    if (id0 == 0) return 0;
    void* const rec = F5bdef0_P(h2::vcall<uint32_t>(F5bdef0_Tab(nullptr), 23, id0));
    if (rec == nullptr) return 0;
    if (h2::rd<uint8_t>(rec, 0x1C) != 0) {
        do {
            void* const g = h2::rdp(rec, 0);
            if (F5bdef0_Lookup(self) != nullptr) {
                void* const r = F5bdef0_Lookup(self);
                const uint32_t n = h2::rd<uint8_t>(r, 0x1C);
                for (uint32_t i = 0; i < n; ++i) {
                    if (h2::rdp(r, 4 * i) == g) {
                        void* const r2 = F5bdef0_Lookup(self);
                        h2::callThis<uint32_t>(0x005BA8E0, r2, g);
                        h2::vcall<uint32_t>(g, 210, self);
                        break;
                    }
                }
            }
            h2::callThis<uint32_t>(0x005BAD80, self, g);
        } while (h2::rd<uint8_t>(rec, 0x1C) != 0);
    }
    void* engine = nullptr;
    void* const tab = F5bdef0_Tab(&engine);
    const uint32_t r = F5bdef0_Vf21(tab, engine, rec);
    h2::wr<uint16_t>(self, 0x5C, 0);
    return r;
}

} // namespace h2::impl
