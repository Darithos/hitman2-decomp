// CMapMenu_OnWindowClose -- 0x0053D210 -- guimain.cpp: CMapMenu::OnWindowClose(unsigned int, bool). Looks up a scene value, and when the bool is set unpauses the
// scene and sends a message to the menu's window; always sends a second message, releases the input action owner and chains to CMenuWindow::OnWindowClose.
//
//   uint32_t __thiscall CMapMenu_OnWindowClose(void* this, uint32_t id, uint32_t flag);     // RET 8; flag is a bool (only BL tested; the full dword is passed on)
//
//   eng() = [[0x006A8C64]+0x98] (re-read from the global at every use)
//   com = 0x00422270(eng());                                   // ZEngineDataBase::GetSceneCom, __thiscall RET 0
//   v = 0; com->vf34(0x00686370, &v);                         // [vt+0x88] RET 8 (receiver: the scene com, class unknown; writes v)
//   if (byte flag) {
//       this->vf33()->vf188(0);                                // CMapMenu vtable 0x0065ACA0 (slot 44 = this function) slot 33 = 0x00530EB0 = [this+0x6E]->GetSystem()
//                                                              // (ZWINGROUP slot 170 = 0x004B9180): a ZWINDOWS; ZWINDOWS (0x0064FC00) slot 188 = 0x004BD7D0, RET 4
//       0x0041D0A0(eng(), 0);                                   // ZEngineDataBase::PauseScene(false), __thiscall RET 4
//       vt = *[this+0x6E];                                      // the window's vtable is read BEFORE the message is registered,
//       m = 0x004206E0(eng(), 0x00690BD0, 0, 0x00691548, 0xD1C);   // RegisterZMsg, __thiscall RET 16
//       vt[71]([this+0x6E] (re-read), v, m, 0);                // [vt+0x11C] ZWINGROUP family slot 71 = 0x0043E460, RET 12 (every class of the family)
//       w = this->vf33();
//       if (byte [this+0x9C] == 0) [w+0x68]->vf142();           // [vt+0x238], no stack argument (receiver unknown; 0 pops = the original's own ESP-relative balance)
//   }
//   vt = *[this+0x6E]; m = 0x004206E0(eng(), 0x006914A8, 0, 0x00691548, 0xD24); vt[71]([this+0x6E], v, m, 0);
//   [sys+0x1704]->vf26(0x00688A04);                             // [vt+0x68] RET 4 (input actions object, class unknown)
//   0x00409570([sys+0x1704] (re-read), 0x00691428, 0);          // ZInputActions::MakeActionExclusiveOwnerOfNodes, __thiscall RET 8
//   return 0x0054C320(this, id, flag);                          // CMenuWindow::OnWindowClose, __thiscall RET 8: writes the full EAX on every path
//
// The `push 0` at 0x0053D288 / 0x0053D2DD before each RegisterZMsg call is the THIRD argument of the slot-71 call (the nested-call push order of MSVC 6):
// RegisterZMsg pops its own 4 (RET 16) and slot 71 pops 3 in every class of the receiver's family (ZWINGROUP and all subclasses: 0x0043E460), so the
// pushes balance per call; the PS2 twin has the same shape (vf(win, v, RegisterZMsg(...), 0)). Not a split pop, written in C++.
// Rule (m): slot 188's census disagreement (ZBUTTON 0 vs ZWINDOWS 1) cannot reach the site: the receiver is GetSystem's ZWINDOWS (no subclass), pops 1.
// Not naked: no EAX/EDX/x87 subtleties. Verified in the function lab (tests/lab/CMapMenu_OnWindowClose.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
typedef uint32_t(__thiscall* CMapMenu_OnWindowClose_Slot71)(void*, uint32_t, uint32_t, uint32_t);

void CMapMenu_OnWindowClose_Send(void* self, uint32_t v, uint32_t name, uint32_t id) {
    void* vt = h2::rdp(h2::rdp(self, 0x6E), 0);
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t m = h2::callThis<uint32_t>(0x004206E0, eng, name, 0u, 0x00691548u, id);
    const auto fn = reinterpret_cast<CMapMenu_OnWindowClose_Slot71>(h2::rdp(vt, 0x11C));
    fn(h2::rdp(self, 0x6E), v, m, 0u);
}
} // namespace

uint32_t __fastcall CMapMenu_OnWindowClose(void* self, void* /*edx*/, uint32_t id, uint32_t flag) {
    void* com = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t v = 0;
    h2::vcall<uint32_t>(com, 34, 0x00686370u, &v);
    const uint32_t local = v;
    if ((flag & 0xFFu) != 0) {
        h2::vcall<uint32_t>(h2::vcall<void*>(self, 33), 188, 0u);
        h2::callThis<uint32_t>(0x0041D0A0, h2::rdp(h2::gp(0x006A8C64), 0x98), 0u);
        CMapMenu_OnWindowClose_Send(self, local, 0x00690BD0u, 0xD1Cu);
        void* w = h2::vcall<void*>(self, 33);
        if (h2::rd<uint8_t>(self, 0x9C) == 0) h2::vcall<uint32_t>(h2::rdp(w, 0x68), 142);
    }
    CMapMenu_OnWindowClose_Send(self, local, 0x006914A8u, 0xD24u);
    h2::vcall<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x1704), 26, 0x00688A04u);
    h2::callThis<uint32_t>(0x00409570, h2::rdp(h2::gp(0x006A8C64), 0x1704), 0x00691428u, 0u);
    return h2::callThis<uint32_t>(0x0054C320, self, id, flag);
}

} // namespace h2::impl
