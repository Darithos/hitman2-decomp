// CMAINCAMERACONTROL_Command -- 0x004C6460 -- cameracontrol.cpp (PS2 twin: CMAINCAMERACONTROL::Command(unsigned short, void*)): the main camera control's command handler (a vtable slot:
// 0x0065282C holds it; no direct caller). The command word is compared with the command ids the object keeps in its (unaligned) word fields.
//
//   uint32_t __thiscall CMAINCAMERACONTROL_Command(void* this, uint16_t cmd, void* arg);   // RET 8; EAX = 0 on every path (`xor eax,eax`)
//
//   cmd == [this+0xB9]: (this+0xC1)->vf1(arg)  (REFTAB::Add, +0x04, 1 arg);    this->vf33(4, 0)  (+0x84, RET 8)
//   cmd == [this+0xBB]: (this+0xC1)->vf15(arg) (REFTAB::Remove, +0x3C, 1 arg); this->vf33(5, 0)
//   cmd == [this+0xB7]: if (arg) *(uint32_t*)arg = [this+0x72]
//   cmd == [this+0xAB]: [this+0xAD] = arg          cmd == [this+0x9B]: [this+0x72] = arg
//   cmd == [this+0xB3]: for (n = [[this+0xAD]+0x72] (if [this+0xAD] != 0); n; n = [n+0xC]) [this+0x6E]->vf71([n], (uint16_t)[this+0xB3], arg)   (+0x11C, RET 0xC; [this+0x6E] and the word re-read each time)
//   cmd == [this+0xB5]: the same loop with [this+0xB5] and 0
//   cmd == [this+0x175]: [this+0x177] = arg
//   cmd == [this+0xBF]: o = g_pSysInterface->vf26()  (+0x68, no args);  [this+0x88] = o->vf20(0x00688960 (the address of a global), 1.0f)  (+0x50, RET 8, float result in ST0)
// The float result is stored by a small naked helper (`call [vt+0x50] ; fstp dword ptr [dst]`): the ST0 value goes to memory exactly as the original's FSTP stores it.
// Slots: this->vf33 from the PS2 twin's `this+0x88` call (two arguments, the audit's pop set for this site is {2}); the receivers of vf71 / vf26 / vf20 / vf1 / vf15 are loaded pointers
// (receiver unknown, argument counts from the pushes: no leftover push, every call's pushes are its own).
// Verified in tests/lab/CMAINCAMERACONTROL_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// *dst = o->vf20(a, 1.0f) (+0x50, 2 stack arguments, float result in ST0 stored with FSTP).
__declspec(naked) void __fastcall CMAINCAMERACONTROL_Command_F20(void* /*o*/, void* /*dst*/, uint32_t /*a*/) {
    __asm {
        push esi
        mov  esi, edx
        push 0x3f800000
        push dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x50]
        fstp dword ptr [esi]
        pop  esi
        ret  4
    }
}
} // namespace

uint32_t __fastcall CMAINCAMERACONTROL_Command(void* self, void* /*edx*/, uint32_t cmd32, uint32_t arg) {
    const uint16_t cmd = static_cast<uint16_t>(cmd32);
    void* const refs = static_cast<uint8_t*>(self) + 0xC1;
    if (cmd == h2::rd<uint16_t>(self, 0xB9)) {
        h2::vcall<uint32_t>(refs, 1, arg);
        h2::vcall<uint32_t>(self, 33, 4u, 0u);
        return 0;
    }
    if (cmd == h2::rd<uint16_t>(self, 0xBB)) {
        h2::vcall<uint32_t>(refs, 15, arg);
        h2::vcall<uint32_t>(self, 33, 5u, 0u);
        return 0;
    }
    if (cmd == h2::rd<uint16_t>(self, 0xB7)) {
        if (arg != 0) h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(arg)), 0, h2::rd<uint32_t>(self, 0x72));
        return 0;
    }
    if (cmd == h2::rd<uint16_t>(self, 0xAB)) { h2::wr<uint32_t>(self, 0xAD, arg); return 0; }
    if (cmd == h2::rd<uint16_t>(self, 0x9B)) { h2::wr<uint32_t>(self, 0x72, arg); return 0; }
    for (const uint32_t off : {0xB3u, 0xB5u}) {
        if (cmd != h2::rd<uint16_t>(self, off)) continue;
        void* const p = h2::rdp(self, 0xAD);
        if (!p) return 0;
        for (void* n = h2::rdp(p, 0x72); n; n = h2::rdp(n, 0xC))
            h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 71, h2::rd<uint32_t>(n, 0), static_cast<uint32_t>(h2::rd<uint16_t>(self, off)), off == 0xB3u ? arg : 0u);
        return 0;
    }
    if (cmd == h2::rd<uint16_t>(self, 0x175)) { h2::wr<uint32_t>(self, 0x177, arg); return 0; }
    if (cmd == h2::rd<uint16_t>(self, 0xBF)) {
        void* const o = h2::vcall<void*>(h2::gp(0x006A8C64), 26);
        CMAINCAMERACONTROL_Command_F20(o, static_cast<uint8_t*>(self) + 0x88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00688960))));
    }
    return 0;
}

} // namespace h2::impl
