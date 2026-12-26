// CNewDialogCamera_Command -- 0x004C98D0 -- newdialogcamera.cpp: CNewDialogCamera::Command(unsigned short cmd, void* data) (PS2 twin name), vtable slot 13 of the
// vtable 0x006529C8 that the constructor stores (`mov dword ptr [esi],0x6529C8` at 0x004CAEBB; the slot entry 0x006529FC holds 0x004C98D0). The command word is compared
// with six command ids kept in this (words at +0x77 / +0x7B / +0x7F / +0x7D / +0x81 / +0x83, in that order):
//   +0x77: *(uint32_t*)data = 0; if (byte this[0x91]) *(uint32_t*)data = 0x45BB8000 (6000.0f).
//   +0x7B: this[0x89] = data[0]; this[0x8D] = data[1]; a = GeomRefToPtr(eng, data[0]); b = GeomRefToPtr(eng, this[0x8D] (re-read)); this[0x9A] = this[0x89];
//          if (a && b && a->vf115(0x200027) (AL) && b->vf115(0x200027) (AL)) { byte this[0x91] = 1; Attach(this[0x85] word); }  CalcCameraPoses 0x004C9DB0(this); this->vf11().
//   +0x7F: swap the dwords this[0x89] / this[0x8D].
//   +0x7D: byte this[0x91] = 0; Attach(this[0x87] word).
//   +0x81: this[0x10E] = data; byte this[0x72] = 1; Notify(0x00684994, 0x00688930 "DisableCUI", 0x84); [sys+0x1704]->vf27(0x0068B2B0 "T1Control"); this->vf11().
//   +0x83: byte this[0x72] = 0; Notify(0x00684994, 0x006889AC "EnableCUI", 0x90); [sys+0x1704]->vf26(0x0068B2B0).
// where eng = [g_pSysInterface+0x98] (re-read at every use), s = GetSceneCom 0x00422270(eng), and
//   Attach(w):  v = 0; s->vf34(0x006875E4 "rActiveCameraList", &v); g = this[0x6E]; vt = *g; r = GeomPtrToRef 0x00424310(eng, g); vt[71](g, v, w, r)
//   Notify(name, txt, line): v = 0; s->vf34(name, &v); if (v) { vt = *this[0x6E]; id = 0x004206E0(eng, txt, 0, 0x0068B284, line); vt[71](this[0x6E] (re-read), v, id, 0) }
//
//   uint32_t __thiscall CNewDialogCamera_Command(CNewDialogCamera* this, unsigned short cmd, void* data);    // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
// Only the low word of cmd is compared (`mov ax,[esp+4] ; cmp ax,[esi+N]`). The original keeps the scene variable v in its own argument slot (cmd's slot: `lea ecx,[esp+0x14]`,
// writes own arg slot; RET 8 = callee-pop, so the caller never sees it); here it is a local (the address is only handed to s->vf34, which writes one dword through it).
// vt[71] is called through the vtable pointer read BEFORE GeomPtrToRef / 0x004206E0 (as the original keeps it in EBX / EBP); the receiver of the Notify call is re-read.
// In Notify the 0 pushed before the 0x004206E0 call is the THIRD argument of vf71 (nested call shape: 0x004206E0 pops its four, RET 16; vf71 pops three, as at the other two
// vf71 sites of this function, which push three dwords directly).
// Pop counts: this[0x6E] slots 71 / 115 = ZGEOM SendCommand 0x0043E460 (RET 12) / IsDerivedFrom 0x0043E880 (RET 4) in ZGEOM's vtable 0x006412F8; this slot 11 = 0x004C9BE0
// (vtable 0x006529C8, plain RET); s slot 34: two pops (the frame reads the arg slot [esp+0x14] right after the call); [sys+0x1704] slots 26 / 27: one pop (ZInputActions,
// RET 4 as in CMapMenu_OnWindowClose / ZHITMAN2_vf338). GeomRefToPtr 0x00424330 / GeomPtrToRef 0x00424310: __thiscall RET 4; GetSceneCom 0x00422270: plain RET.
// Global: g_pSysInterface 0x006A8C64 (pointer, unchecked, re-read at every use as in the original).
// Verified in the function lab (tests/lab/CNewDialogCamera_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
void* CNewDialogCamera_Command_eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }

void CNewDialogCamera_Command_attach(void* self, uint32_t wordOff) {
    void* const s = h2::callThis<void*>(0x00422270, CNewDialogCamera_Command_eng());
    uint32_t v = 0;
    h2::vcall<uint32_t>(s, 34, 0x006875E4u, &v);
    void* const g = h2::rdp(self, 0x6E);
    void* const eng = CNewDialogCamera_Command_eng();
    void* const* const vt = static_cast<void* const*>(h2::rdp(g, 0));
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, eng, g);
    const uint32_t w = h2::rd<uint16_t>(self, wordOff);
    h2::callThis<uint32_t>(reinterpret_cast<uintptr_t>(vt[71]), g, v, w, r);
}

void CNewDialogCamera_Command_notify(void* self, uint32_t txt, uint32_t line) {
    void* const s = h2::callThis<void*>(0x00422270, CNewDialogCamera_Command_eng());
    uint32_t v = 0;
    h2::vcall<uint32_t>(s, 34, 0x00684994u, &v);
    if (v != 0) {
        void* const eng = CNewDialogCamera_Command_eng();
        void* const* const vt = static_cast<void* const*>(h2::rdp(h2::rdp(self, 0x6E), 0));
        const uint32_t id = h2::callThis<uint32_t>(0x004206E0, eng, txt, 0u, 0x0068B284u, line);
        h2::callThis<uint32_t>(reinterpret_cast<uintptr_t>(vt[71]), h2::rdp(self, 0x6E), v, id, 0u);
    }
}
} // namespace

uint32_t __fastcall CNewDialogCamera_Command(void* self, void* /*edx*/, uint32_t cmd, void* data) {
    const uint16_t c = static_cast<uint16_t>(cmd);
    if (c == h2::rd<uint16_t>(self, 0x77)) {
        h2::wr<uint32_t>(data, 0, 0u);
        if (h2::rd<uint8_t>(self, 0x91) != 0) h2::wr<uint32_t>(data, 0, 0x45BB8000u);
        return 0;
    }
    if (c == h2::rd<uint16_t>(self, 0x7B)) {
        const uint32_t d0 = h2::rd<uint32_t>(data, 0);
        h2::wr<uint32_t>(self, 0x89, d0);
        h2::wr<uint32_t>(self, 0x8D, h2::rd<uint32_t>(data, 4));
        void* const a = h2::callThis<void*>(0x00424330, CNewDialogCamera_Command_eng(), d0);
        const uint32_t ref2 = h2::rd<uint32_t>(self, 0x8D);
        void* const b = h2::callThis<void*>(0x00424330, CNewDialogCamera_Command_eng(), ref2);
        h2::wr<uint32_t>(self, 0x9A, h2::rd<uint32_t>(self, 0x89));
        if (a != nullptr && b != nullptr && (h2::vcall<uint32_t>(a, 115, 0x00200027u) & 0xFFu) != 0 &&
            (h2::vcall<uint32_t>(b, 115, 0x00200027u) & 0xFFu) != 0) {
            h2::wr<uint8_t>(self, 0x91, 1);
            CNewDialogCamera_Command_attach(self, 0x85);
        }
        h2::callThis<uint32_t>(0x004C9DB0, self);
        h2::vcall<uint32_t>(self, 11);
        return 0;
    }
    if (c == h2::rd<uint16_t>(self, 0x7F)) {
        const uint32_t x = h2::rd<uint32_t>(self, 0x89);
        const uint32_t y = h2::rd<uint32_t>(self, 0x8D);
        h2::wr<uint32_t>(self, 0x8D, x);
        h2::wr<uint32_t>(self, 0x89, y);
        return 0;
    }
    if (c == h2::rd<uint16_t>(self, 0x7D)) {
        h2::wr<uint8_t>(self, 0x91, 0);
        CNewDialogCamera_Command_attach(self, 0x87);
        return 0;
    }
    if (c == h2::rd<uint16_t>(self, 0x81)) {
        h2::wr<uint32_t>(self, 0x10E, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)));
        h2::wr<uint8_t>(self, 0x72, 1);
        CNewDialogCamera_Command_notify(self, 0x00688930u, 0x84u);
        h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 27, 0x0068B2B0u);
        h2::vcall<uint32_t>(self, 11);
        return 0;
    }
    if (c == h2::rd<uint16_t>(self, 0x83)) {
        h2::wr<uint8_t>(self, 0x72, 0);
        CNewDialogCamera_Command_notify(self, 0x006889ACu, 0x90u);
        h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 26, 0x0068B2B0u);
    }
    return 0;
}

} // namespace h2::impl
