// CMainMenu_OnCommand -- 0x0054D730 -- mainmenu.cpp, CMainMenu::OnCommand(id): a switch over the command id (byte index table 0x0054D8C4 -> jump table 0x0054D89C):
//   1:   if (G.vf39("...", 2) != 0) (G = 0x00422260(), slot 39 = [vtbl+0x9C], RET 8; string 0x0068C754) this->vf33()->vf183(this[+0xB8]) else this->vf33()->vf183(this[+0xA8])
//   2 / 4 / 5: this->vf33()->vf183(this[+0xA0] / this[+0x9C] / this[+0xA4])            (slot 33 = [vtbl+0x84], no argument; slot 183 = [vtbl+0x2DC], RET 4)
//   3:   0x0054D960(this, 0x1F) (RET 4)          31: 0x0041CD80([sys+0x98]) (no stack argument)
//   99:  G.vf26(0x0068459C, 0, 0) (slot 26 = [vtbl+0x68], RET 12), then 0x0054DB30(this)
//   100: 0x0054D9C0(this)                        101: e = this[+0xBD]; 0x0054D9C0(this); this->vf35(e) (slot 35 = [vtbl+0x8C], RET 4)
//   other ids: nothing.
//
//   uint32_t __thiscall CMainMenu_OnCommand(void* this, uint32_t id);   // RET 4
//   EAX: AL = 0 (`xor al,al` before every RET); bits 8..31 are those of the last call's EAX, or of id - 1 for an id with no case.
// Callee-EAX: every call whose EAX reaches the RET (and G.vf39, whose full EAX is tested) is made through a naked preload thunk that enters the callee with the original's EAX:
// the receiver for vf183 / vf39 / vf26, this's vtable pointer for vf35, id - 1 for 0x0054D960 / 0x0041CD80 / 0x0054D9C0, the vf26 result for 0x0054DB30.
// jump table -> switch. Slots: receivers unknown (no vtable stored here), assumed to pop as pushed. G = 0x00422260() reads [0x006A8C84] (ECX = [sys+0x98] is loaded and ignored).
// Global: g_pSysInterface 0x006A8C64 (read in the cases 1, 31 and 99).
// Verified in the function lab (tests/lab/CMainMenu_OnCommand.cpp). Not hooked into the game. Size 361.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(target, ecx, eax): calls target (no stack argument) with ECX and EAX loaded; returns its EAX.
__declspec(naked) uint32_t __stdcall CMainMenu_OnCommand_Call0(uintptr_t /*t*/, const void* /*ecx*/, uint32_t /*eax*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
// __stdcall(target, ecx, eax, a): one stack argument (the callee pops it).
__declspec(naked) uint32_t __stdcall CMainMenu_OnCommand_Call1(uintptr_t /*t*/, const void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
// __stdcall(target, ecx, eax, a, b): two stack arguments.
__declspec(naked) uint32_t __stdcall CMainMenu_OnCommand_Call2(uintptr_t /*t*/, const void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [esp + 12]
        ret  20
    }
}
// __stdcall(target, ecx, eax, a, b, c): three stack arguments.
__declspec(naked) uint32_t __stdcall CMainMenu_OnCommand_Call3(uintptr_t /*t*/, const void* /*ecx*/, uint32_t /*eax*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        call dword ptr [esp + 16]
        ret  24
    }
}
uintptr_t CMainMenu_OnCommand_Slot(const void* obj, unsigned slot) { return h2::rd<uint32_t>(h2::rdp(obj, 0), 4 * slot); }
uint32_t CMainMenu_OnCommand_Show(void* self, uint32_t off) {
    void* w = h2::vcall<void*>(self, 33);
    const uint32_t v = h2::rd<uint32_t>(self, off);
    return CMainMenu_OnCommand_Call1(CMainMenu_OnCommand_Slot(w, 183), w, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(w)), v);
}
} // namespace

uint32_t __fastcall CMainMenu_OnCommand(void* self, void* /*edx*/, uint32_t id) {
    const uint32_t k = id - 1u;
    uint32_t r;
    switch (id) {
    case 1: {
        void* g = h2::callThis<void*>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98));
        const uint32_t t = CMainMenu_OnCommand_Call2(CMainMenu_OnCommand_Slot(g, 39), g, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g)),
                                                     static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068C754))), 2u);
        r = CMainMenu_OnCommand_Show(self, t != 0 ? 0xB8 : 0xA8);
        break;
    }
    case 2: r = CMainMenu_OnCommand_Show(self, 0xA0); break;
    case 4: r = CMainMenu_OnCommand_Show(self, 0x9C); break;
    case 5: r = CMainMenu_OnCommand_Show(self, 0xA4); break;
    case 3: r = CMainMenu_OnCommand_Call1(h2::resolveCall(0x0054D960), self, k, 0x1Fu); break;
    case 31: r = CMainMenu_OnCommand_Call0(h2::resolveCall(0x0041CD80), h2::rdp(h2::gp(0x006A8C64), 0x98), k); break;
    case 99: {
        void* g = h2::callThis<void*>(0x00422260, h2::rdp(h2::gp(0x006A8C64), 0x98));
        const uint32_t t = CMainMenu_OnCommand_Call3(CMainMenu_OnCommand_Slot(g, 26), g, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g)),
                                                     static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068459C))), 0u, 0u);
        r = CMainMenu_OnCommand_Call0(h2::resolveCall(0x0054DB30), self, t);
        break;
    }
    case 100: r = CMainMenu_OnCommand_Call0(h2::resolveCall(0x0054D9C0), self, k); break;
    case 101: {
        const uint32_t e = h2::rd<uint32_t>(self, 0xBD);
        CMainMenu_OnCommand_Call0(h2::resolveCall(0x0054D9C0), self, k);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        r = CMainMenu_OnCommand_Call1(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 4 * 35), self, vt, e);
        break;
    }
    default: r = k; break;
    }
    return r & 0xFFFFFF00u;
}

} // namespace h2::impl
