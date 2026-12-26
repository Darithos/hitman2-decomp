// ZSIGTE_Command -- 0x004A2CF0 -- ZSIGTE::Command(unsigned short msg, void* data) (sigtecon.cpp): the message handler of the sight/te controller. Compares
// the message id with the ids registered in InitData and dispatches: update the crosshair, show/hide the referenced geom, activate, a small state machine
// driven by data[0] (2 = copy a vector, 4 = push a mode (first push shows the geom), 5 = pop it (last pop hides it)), or answer a query with two dwords.
//
//   uint32_t __thiscall ZSIGTE_Command(ZSIGTE* this, uint16_t msg, void* data);   // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
// Callees: 0x004A2B50 UpdateCrossHair (__thiscall, no stack argument, RET); 0x00424330 GeomRefToPtr(db, ref) (__thiscall, 1 arg; db = [g_pSysInterface+0x98]);
// 0x004A2770 Activate(bool) (__thiscall, 1 arg, RET 4). Virtual calls on ZGEOM-family receivers (the geom from GeomRefToPtr, and the geom at this+0x78
// that InitData copies from this+0x6E): slot 48 (+0xC0, 1 arg: show/hide; ZGEOM 0x006412F8 slot 48 = 0x0043D200, RET 4), slot 11 (+0x2C) and slot 12
// (+0x30) (no arg; ZGEOM 0x0043B950 / 0x0043B960, plain RET). The receiver family agrees on these pop counts (only ZWINOBJSPRITEHOLDER, a UI class, differs).
// Only the low 16 bits of the msg argument are compared (`mov di,[esp+0xC]`). At 0x004A2D3B the original pushes ECX after `setz cl`: the bool's upper 24
// bits are whatever GeomRefToPtr left in ECX; this version pushes a clean 0/1 (every ZGEOM-family slot-48 target that was read takes only the byte:
// 0x0043D200 -> 0x005BC210 `mov al,[esp+4]`, 0x004BF610, 0x004654A0).
// Global: g_pSysInterface 0x006A8C64 (pointer, unchecked). Verified in tests/lab/ZSIGTE_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSIGTE_Command(void* self, void* /*edx*/, uint32_t msgArg, void* data) {
    const uint16_t msg = (uint16_t)msgArg;
    if (msg == h2::rd<uint16_t>(self, 0xF9)) h2::callThis<uint32_t>(0x004A2B50, self);
    if (msg == h2::rd<uint16_t>(self, 0xF7)) {
        const uint32_t ref = h2::rd<uint32_t>(self, 0xED);
        void* const geom = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
        if (geom) h2::vcall<uint32_t>(geom, 48, (uint32_t)(data == nullptr));
        return 0;
    }
    if (msg == h2::rd<uint16_t>(self, 0x72)) {
        h2::callThis<uint32_t>(0x004A2770, self, (uint32_t)(data == nullptr));
        return 0;
    }
    if (msg == h2::rd<uint16_t>(self, 0x91)) {
        switch (h2::rd<uint32_t>(data, 0)) {
            case 2:
                h2::wr<uint32_t>(self, 0xA7, h2::rd<uint32_t>(data, 4));
                h2::wr<uint32_t>(self, 0xAB, h2::rd<uint32_t>(data, 8));
                h2::wr<uint32_t>(self, 0xAF, h2::rd<uint32_t>(data, 0xC));
                break;
            case 4: {
                const int32_t n = h2::rd<int32_t>(self, 0xFC);
                h2::wr<int32_t>(self, 0xFC, n + 1);
                if (n == 0) {
                    h2::vcall<uint32_t>(h2::rdp(self, 0x78), 48, 1u);
                    h2::vcall<uint32_t>(h2::rdp(self, 0x78), 11);
                    h2::wr<uint32_t>(self, 0xA3, h2::rd<uint32_t>(self, 0x9F));
                    h2::wr<uint32_t>(self, 0x9F, h2::rd<uint32_t>(data, 0));
                    return 0;
                }
                break;
            }
            case 5: {
                const int32_t n = h2::rd<int32_t>(self, 0xFC) - 1;
                h2::wr<int32_t>(self, 0xFC, n);
                if (n <= 0) {
                    if (h2::rd<uint32_t>(self, 0x74) != 0) {
                        h2::vcall<uint32_t>(h2::rdp(self, 0x78), 48, 0u);
                        h2::vcall<uint32_t>(h2::rdp(self, 0x78), 12);
                    }
                    h2::wr<uint32_t>(self, 0x9F, h2::rd<uint32_t>(self, 0xA3));
                    h2::wr<uint32_t>(self, 0xFC, 0u);
                    return 0;
                }
                break;
            }
            default:
                break;
        }
        h2::wr<uint32_t>(self, 0x9F, h2::rd<uint32_t>(data, 0));
        return 0;
    }
    if (msg == h2::rd<uint16_t>(self, 0xB3)) {
        h2::wr<uint32_t>(data, 0, h2::rd<uint32_t>(self, 0xB5));
        h2::wr<uint32_t>(data, 4, h2::rd<uint32_t>(self, 0xB9));
    }
    return 0;
}

} // namespace h2::impl
