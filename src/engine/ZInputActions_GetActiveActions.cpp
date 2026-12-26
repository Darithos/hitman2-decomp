// ZInputActions::GetActiveActions -- 0x00409710 -- actions.cpp: collects the active actions: walks the action sets of this object ([this+0x121C], iterated with slots 18 / 20) and, for every action of every set ([set+0x1D]),
// asks 0x0040B8B0 (kind 0) / 0x0040A870 (kind 1) whether it is active; each active one is appended to the collector a1 through its slot 1.
//   if (!(L = [this+0x121C])) return entryEax;   L->vf18(&it) (+0x48, 1 arg);   e = [this+0x121C]->vf20(&it) (+0x50, 1 arg: returns the element, sets it);
//   while (it[0] != 0) {  if (I = [e+0x1D]) {  I->vf18(&it2);  s = [e+0x1D]->vf20(&it2);   while (it2[0] != 0) {
//             k = [s];   if (k == 0) { if (0x0040B8B0([s+4]) (thiscall, RET 0, AL)) a1->vf1(s) (+4, 1 arg) }   else if (k == 1) { if (0x0040A870([s+4]) (thiscall, RET 0, AL)) a1->vf1(s) }
//             s = [e+0x1D]->vf20(&it2) } }
//        e = [this+0x121C]->vf20(&it) }
//
//   uint32_t __thiscall ZInputActions_GetActiveActions(void* this, void* a1);   // RET 4
//   EAX AT THE RET: the caller's EAX (entryEax) when [this+0x121C] is null; otherwise the last iterator cell value, which is zero at every exit (the loops end when the cell is 0): 0.
//   `entryEax` is the second parameter (the hook stub's convention: the caller's EAX arrives in EDX).
//   receiver unknown slots 18 / 20 / 1. No globals. Direct calls 0x0040B8B0 / 0x0040A870 via h2::callThis: they read ECX (the action's target) first and never EDX (disassembled); in the original EDX is rewritten before its next use.
// Verified in the function lab (tests/lab/ZInputActions_GetActiveActions.cpp; EaxThunk for the original). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZInputActions_GetActiveActions(void* self, uint32_t entryEax, void* a1) {
    if (h2::rdp(self, 0x121C) == nullptr) return entryEax;
    // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
    uint32_t it[3];
    h2::vcall<uint32_t>(h2::rdp(self, 0x121C), 18, it);
    void* e = h2::vcall<void*>(h2::rdp(self, 0x121C), 20, it);
    while (it[0] != 0) {
        if (h2::rdp(e, 0x1D) != nullptr) {
        // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
            uint32_t it2[3];
            h2::vcall<uint32_t>(h2::rdp(e, 0x1D), 18, it2);
            void* s = h2::vcall<void*>(h2::rdp(e, 0x1D), 20, it2);
            while (it2[0] != 0) {
                const uint32_t kind = h2::rd<uint32_t>(s, 0);
                if (kind == 0) {
                    if (h2::callThis<uint8_t>(0x0040B8B0, h2::rdp(s, 4)) != 0) h2::vcall<uint32_t>(a1, 1, s);
                } else if (kind == 1) {
                    if (h2::callThis<uint8_t>(0x0040A870, h2::rdp(s, 4)) != 0) h2::vcall<uint32_t>(a1, 1, s);
                }
                s = h2::vcall<void*>(h2::rdp(e, 0x1D), 20, it2);
            }
        }
        e = h2::vcall<void*>(h2::rdp(self, 0x121C), 20, it);
    }
    return it[0];
}

} // namespace h2::impl
