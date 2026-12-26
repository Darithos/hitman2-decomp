// FUN_004d6200 -- 0x004D6200 -- hm2lights.cpp: a light switch / toggle command: `id` (a word) is compared with three ids of the object; matching ids toggle or set the state byte and refresh the light.
//
//   uint32_t __thiscall FUN_004d6200(void* this, uint16_t id, uint32_t /*unused*/);     // RET 8 (the second stack argument is never read); EAX = 0 on every path (`xor eax,eax` before each RET)
//
//   a = word [+0x77]; b = word [+0x79]; c = word [+0x7B]; state = byte [+0x76]; flag = byte [+0x8D]; ref = dword [+0x85]; obj = dword [+0x6E]
//   if (id == a || id == b) {
//       if (id == a) [+0x76] = 1; else if (id == b) [+0x76] = 0;                          // (`cmp di,ax` is re-tested: when id == a the first branch wins)
//       0x004D5D30(this, [+0x76]);                                                       // __thiscall, RET 4
//       if ([+0x8D]) 0x004D6310(this);                                                  // RET 0
//       else if (g = 0x00424330(eng, [+0x85])) obj->vf72(g, word [+0x7D], byte [+0x76]);  // [[obj]+0x120], THREE stack arguments (receiver unknown, pop 3 = the original's own balance); eng = [[g_pSysInterface 0x006A8C64]+0x98]
//   }
//   if (id == c) { [+0x76] = ([+0x76] == 0);  0x004D6350(this);
//                  if ([+0x8D]) 0x004D6310(this);
//                  else if (g = 0x00424330(eng, [+0x85])) obj->vf72(g, word [+0x7D], byte [+0x76]);   (the same call; its pushes are `edi, edi, eax`)
//                  0x004D5D30(this, [+0x76]);   return 0; }
//   return 0;
// EAX is 0 at every RET. Every field is read right before its use (the callees are mocked to rewrite the object in the lab). Direct callees + one virtual call (result ignored). The 16-bit compares read words.
// Verified in the function lab (tests/lab/FUN_004d6200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d6200(void* self, void* /*edx*/, uint32_t idArg, uint32_t /*unused*/) {
    const uint16_t id = static_cast<uint16_t>(idArg);
    const uint16_t a = h2::rd<uint16_t>(self, 0x77);
    auto refresh = [&]() {                                    // 0x004D5D30(this, [+0x76])
        h2::callThis<uint32_t>(0x004D5D30, self, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x76)));
    };
    auto notify = [&]() {                                     // GeomRefToPtr + vf72 on [+0x6E]
        const uint32_t ref = h2::rd<uint32_t>(self, 0x85);
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, eng, ref);
        if (g != 0) {
            void* const obj = h2::rdp(self, 0x6E);
            const uint32_t st = h2::rd<uint8_t>(self, 0x76);
            const uint32_t w = h2::rd<uint16_t>(self, 0x7D);
            h2::vcall<uint32_t>(obj, 72, g, w, st);
        }
    };

    bool toState = id == a || id == h2::rd<uint16_t>(self, 0x79);
    if (toState) {
        if (id == a) h2::wr<uint8_t>(self, 0x76, 1);
        else if (id == h2::rd<uint16_t>(self, 0x79)) h2::wr<uint8_t>(self, 0x76, 0);
        refresh();
        if (h2::rd<uint8_t>(self, 0x8D) != 0) h2::callThis<uint32_t>(0x004D6310, self);
        else notify();
    }
    if (id != h2::rd<uint16_t>(self, 0x7B)) return 0;
    h2::wr<uint8_t>(self, 0x76, h2::rd<uint8_t>(self, 0x76) == 0 ? 1 : 0);
    h2::callThis<uint32_t>(0x004D6350, self);
    if (h2::rd<uint8_t>(self, 0x8D) != 0) {
        h2::callThis<uint32_t>(0x004D6310, self);
        refresh();
        return 0;
    }
    notify();
    refresh();
    return 0;
}

} // namespace h2::impl
