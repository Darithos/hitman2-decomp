// ZSIGTE_GetpCUI -- 0x004A27B0 -- (sigtecon.cpp; called by FrameUpdate at 004A2841) get the engine's object for the ZSIGTE's "CUI" id: when this+0xF3 is still 0 ask the engine sub-object for
// the id registered under a name (0x684994) and cache it at this+0xF3; then look the id up in the engine's object table.
//
//   uint32_t __thiscall ZSIGTE_GetpCUI(void* this);   // plain RET, no stack argument; EAX = 0 (id lookup failed) or the full result of 0x00424330
//
//   if ([this+0xF3] == 0) {
//       eng = [[0x006A8C64] + 0x98];  o = 0x00422270(eng);                    // `lea eax,[ecx+0x1c4b] ; ret`: o = eng + 0x1C4B (a sub-object), writes all of EAX
//       local = 0;  o->vf34(0x00684994, &local);                               // call [edx+0x88], slot 34 (0x88/4), TWO stack args (the immediate pushed last = first argument, then &local)
//       [this+0xF3] = local;  if (local == 0) return 0;                        // EAX = the reloaded local = 0
//   }
//   eng = [[0x006A8C64] + 0x98];  return 0x00424330(eng, [this+0xF3]);        // __thiscall, one stack arg, RET 4 (`mov ecx,[ecx+4] ; jmp 0x00428470`, writes all of EAX); the id is RE-READ from this+0xF3
//
// The original keeps the 4-byte local in the slot made by `push ecx` and reads it back esp-relative AFTER the slot-34 call, so the call must pop both its stack arguments (it does, in the
// real receiver; `receiver unknown slot 34`, balance proves pops = 2, rule (m) not applied). Global: g_pSysInterface 0x006A8C64 (pointer, read twice: once per path, re-read after the call).
// Verified in the function lab (tests/lab/ZSIGTE_GetpCUI.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSIGTE_GetpCUI(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0xF3) == 0u) {
        void* const sys = h2::gp(0x006A8C64);
        void* const eng = h2::rdp(sys, 0x98);
        void* const o = h2::callThis<void*>(0x00422270, eng);
        uint32_t local = 0u;
        h2::vcall<uint32_t>(o, 34, 0x00684994u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&local)));
        const uint32_t v = local;
        h2::wr<uint32_t>(self, 0xF3, v);
        if (v == 0u) return 0u;
    }
    const uint32_t id = h2::rd<uint32_t>(self, 0xF3);
    void* const sys2 = h2::gp(0x006A8C64);
    void* const eng2 = h2::rdp(sys2, 0x98);
    return h2::callThis<uint32_t>(0x00424330, eng2, id);
}

} // namespace h2::impl
