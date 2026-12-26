// ZBoneParticle_FindParticles -- 0x0042D020 -- ZBoneParticle::FindParticles (zboneparticle.cpp): translate a1 through the engine object, then find the index of the first particle record of this object that matches both the
// translated value and a2.
//
//   uint32_t __thiscall ZBoneParticle_FindParticles(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the index (0..count-1) or 0xFFFFFFFF (-1) when none matches
//
//   key = 0x00424300(engine = [g_pSysInterface+0x98], a1);        // thiscall with ECX = engine, one stack argument; a thunk `mov ecx,[ecx+4] ; jmp 0x00428370` (RET 4 of its target)
//   for (i = 0; i < [this+0x1C] (unsigned); ++i) {                 // the table pointer [this+0x20] is read once, each record pointer table[i] is re-read per pass
//       rec = table[i];
//       if (rec->+0x10 == key && rec->+0xC == a2) return i;
//   }
//   return -1;
//
// The call result reaches EAX only through the key (EBX), not as the return value: no callee-EAX issue (EAX at the RET is the index or -1, both full writes). Global g_pSysInterface 0x006A8C64 is read ONCE (before the call).
// pad 0x0042D04D(3 bytes, skipped): the original's loop starts after a `lea ecx,[ecx]` alignment filler that is not reproduced.
// Verified in the function lab (tests/lab/ZBoneParticle_FindParticles.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoneParticle_FindParticles(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t key = h2::callThis<uint32_t>(0x00424300, engine, a1);
    const uint32_t count = h2::rd<uint32_t>(self, 0x1C);
    uint32_t i = 0;
    if (count != 0u) {
        const void* const table = h2::rdp(self, 0x20);
        do {
            const void* const rec = h2::rdp(table, 4u * i);
            if (key == h2::rd<uint32_t>(rec, 0x10) && a2 == h2::rd<uint32_t>(rec, 0xC)) return i;
            ++i;
        } while (i < count);
    }
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
