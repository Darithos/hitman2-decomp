// CWaypointFollow_Command -- 0x0050DC20 -- waypointfollow.cpp (CWaypointFollow::Command(unsigned short, void*)): command hook of the waypoint-follow behaviour. Always returns 0.
//
//   uint32_t __thiscall CWaypointFollow_Command(void* this, uint32_t a1, void* a2);      // RET 8; EAX = 0 on every path (xor eax,eax before each ret); only the low 16 bits of a1 are used
//
//   id = (uint16_t)a1;
//   id == w[+0x1A2] (start): b[+0x19E] = b[+0x1A1] = 1; [+0x15A] = 0; b[+0x19F] = b[+0x1A0] = 0; [+0x162] = a2;
//                            r = (this+0xA2)->vf12(a2);                                         // embedded object at +0xA2: [[this+0xA2]+0x30], one argument, ECX = this+0xA2
//                            g = 0x00424330([[g_pSysInterface]+0x98], r);  [+0x156] = g;           // GeomRefToPtr (thiscall, one argument, plain pointer result)
//                            [+0x15E] = [g+0x18]->vf5();                                         // [[o]+0x14], no argument
//                            q = [[+0x156]+0x18]->vf12(0);                                       // [[o]+0x30], one argument; [+0x156] is re-read
//                            0x0050E580(this, q, this+0x166);                                    // __thiscall, RET 8
//                            [+0x6E]->vf33(this+0x7E, this+0x72);                                // [[o]+0x84], two arguments
//                            [+0x172] = [+0x72]; [+0x176] = [+0x76]; [+0x17A] = [+0x7A];
//   id == w[+0x1A4]: [+0x19A] = 0;      id == w[+0x1A8]: [+0x14E] = *(uint32_t*)a2;      id == w[+0x1A6]: [+0x19A] = 2;
//
// Callee results (r, g, q, the vf5 result) are only stored / passed on: none reaches the EAX of the return (always 0), so no preload thunk is needed. Receivers: the embedded object at +0xA2 and
// the objects reached through the geometry (classes unknown: `receiver unknown slot 12 / 5 / 12 / 33`, pops taken from the pushes: 4 / 0 / 4 / 8). Global read: 0x006A8C64 (pointer).
// Verified in the function lab (tests/lab/CWaypointFollow_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CWaypointFollow_Command(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    const uint16_t id = static_cast<uint16_t>(a1);
    if (id == h2::rd<uint16_t>(self, 0x1A2)) {
        uint8_t* const me = static_cast<uint8_t*>(self);
        void* const emb = me + 0xA2;                                       // the embedded object: its vtable pointer is the dword at +0xA2
        h2::wr<uint8_t>(self, 0x19E, 1);
        h2::wr<uint8_t>(self, 0x1A1, 1);
        h2::wr<uint32_t>(self, 0x15A, 0);
        h2::wr<uint8_t>(self, 0x19F, 0);
        h2::wr<uint8_t>(self, 0x1A0, 0);
        h2::wr<uint32_t>(self, 0x162, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)));
        const uint32_t r = h2::vcall<uint32_t>(emb, 12, a2);
        void* const sysEngine = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const g = h2::callThis<void*>(0x00424330, sysEngine, r);
        h2::wr<uint32_t>(self, 0x156, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g)));
        const uint32_t v5 = h2::vcall<uint32_t>(h2::rdp(g, 0x18), 5);
        h2::wr<uint32_t>(self, 0x15E, v5);
        void* const g2 = h2::rdp(self, 0x156);                             // re-read after the calls
        const uint32_t q = h2::vcall<uint32_t>(h2::rdp(g2, 0x18), 12, 0u);
        h2::callThis<uint32_t>(0x0050E580, self, q, static_cast<void*>(me + 0x166));
        h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 33, static_cast<void*>(me + 0x7E), static_cast<void*>(me + 0x72));
        h2::wr<uint32_t>(self, 0x172, h2::rd<uint32_t>(self, 0x72));
        h2::wr<uint32_t>(self, 0x176, h2::rd<uint32_t>(self, 0x76));
        h2::wr<uint32_t>(self, 0x17A, h2::rd<uint32_t>(self, 0x7A));
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x1A4)) {
        h2::wr<uint32_t>(self, 0x19A, 0);
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x1A8)) {
        h2::wr<uint32_t>(self, 0x14E, h2::rd<uint32_t>(a2, 0));
        return 0u;
    }
    if (id == h2::rd<uint16_t>(self, 0x1A6)) h2::wr<uint32_t>(self, 0x19A, 2);
    return 0u;
}

} // namespace h2::impl
