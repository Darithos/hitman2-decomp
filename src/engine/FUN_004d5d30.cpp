// FUN_004d5d30 -- 0x004D5D30 -- (hm2lights.cpp) walk the list object at [this+0x72] and switch every listed light / object on or off (flag = the stack argument's low byte).
//
//   uint32_t __thiscall FUN_004d5d30(void* this, uint32_t flag);    // RET 4; only the low byte of `flag` is read
//
//   L = [this+0x72]; if (!L) return EAX unchanged;
//   L->slot18(&it); e = L->slot20(&it);                                         // list begin / next (one &iterator argument each); loop while the iterator dword != 0
//   while (it) {
//     o = 0x00424330([g_pSysInterface+0x98], e);                                 // id -> object (thunk, __thiscall, one argument; the global is re-read for every call)
//     if (o) {
//       if (o->slot115(0x80800004)) {                                            // +0x1CC: type test, one argument, result in AL only
//         p = 0x00424330(.., e);
//         if (o->slot115(0x008000F3) || o->slot115(0x008000F7)) 0x00424330(.., e);   // result unused
//         flag ? p->slot128() : p->slot129();                                    // +0x200 / +0x204, no argument
//       } else if (o->slot115(0x0020000B) || o->slot115(0x00200002)) {
//         q = 0x00424330(.., e);
//         flag ? q->slot12() : q->slot11();                                      // +0x30 / +0x2C, no argument
//       }
//     }
//     e = [this+0x72]->slot20(&it);                                              // the list pointer is re-read every round
//   }
//
// EAX AT THE RET: null list -> the caller's EAX unchanged (`entryEax`); otherwise the iterator dword that ended the loop (0).
// Slot numbers: every receiver is a pointer loaded from a field or returned by 0x00424330 (no constructor here stores a vtable); slots = displacement / 4.
// Verified in the function lab (tests/lab/FUN_004d5d30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
void* FUN_004d5d30_Lookup(uint32_t e) { return h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), e); }
bool FUN_004d5d30_Is(void* o, uint32_t type) { return (h2::vcall<uint32_t>(o, 115, type) & 0xFFu) != 0; }
} // namespace

uint32_t __fastcall FUN_004d5d30(void* self, uint32_t entryEax, uint32_t flag) {
    void* const list = h2::rdp(self, 0x72);
    if (!list) return entryEax;
    // RefRun: the REFTAB iterator is 12 bytes (slot 18 0x005AE270 writes [it]=head [it+4]=0 [it+8]=1; docs/ENGINE_NOTES.md); the original reserves 12
    uint32_t it[3];
    h2::vcall<uint32_t>(list, 18, it);
    uint32_t e = h2::vcall<uint32_t>(h2::rdp(self, 0x72), 20, it);
    if (it[0] == 0) return it[0];
    const bool on = (flag & 0xFFu) != 0;
    do {
        void* const o = FUN_004d5d30_Lookup(e);
        if (o) {
            if (FUN_004d5d30_Is(o, 0x80800004u)) {
                void* const p = FUN_004d5d30_Lookup(e);
                if (FUN_004d5d30_Is(o, 0x008000F3u) || FUN_004d5d30_Is(o, 0x008000F7u)) FUN_004d5d30_Lookup(e);
                if (on) h2::vcall<uint32_t>(p, 128);
                else h2::vcall<uint32_t>(p, 129);
            } else if (FUN_004d5d30_Is(o, 0x0020000Bu) || FUN_004d5d30_Is(o, 0x00200002u)) {
                void* const q = FUN_004d5d30_Lookup(e);
                if (on) h2::vcall<uint32_t>(q, 12);
                else h2::vcall<uint32_t>(q, 11);
            }
        }
        e = h2::vcall<uint32_t>(h2::rdp(self, 0x72), 20, it);
    } while (it[0] != 0);
    return it[0];
}

} // namespace h2::impl
