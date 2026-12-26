// CElevatorHouse_Command -- 0x004D22A0 -- elevator.cpp: CElevatorHouse::Command(WORD cmd, void* arg): dispatch a script command by comparing the low word of `cmd` with six command ids stored in
// the object. Vtable slot only (data reference 0x00652FDC: no direct caller).
//
//   uint32_t __thiscall CElevatorHouse_Command(CElevatorHouse* this, uint32_t cmd, void* arg);   // RET 8; EAX = 0 on every path
//
//   w = (WORD)cmd;
//   if (w == [this+0x1D2]) { if (BYTE [this+0x2B8]) 0x004D2770(this, GeomRefToPtr(engine, arg)); }     // OnReqMoveTo; GeomRefToPtr = 0x00424330 (thiscall, RET 4) on [g_pSysInterface+0x98]
//   else if (w == [this+0x1D4]) 0x004D2860(this, GeomRefToPtr(engine, arg));                            // OnReqStop
//   else if (w == [this+0x296]) (this+0x1EA)->vf1(arg);                                                   // embedded REFTAB at this+0x1EA: slot 1 = [vtbl+0x04] (Add), one argument
//   else if (w == [this+0x298]) (this+0x1EA)->vf15(arg);                                                  // slot 15 = [vtbl+0x3C] (Remove), one argument
//   else if (w == [this+0x29E]) { if (arg) arg->vf18(0x00686AB0, (float)([this+0x72] * [0x0063FEE4])); } // slot 18 = [vtbl+0x48], two arguments; x87 fld / fmul / fstp float
//   else if (w == [this+0x2A2]) BYTE [this+0x2B8] = (arg != 0);
//   return 0;
//
// C++ except the float product: it is computed by the original x87 instructions (fld [this+0x72] ; fmul [0x0063FEE4] ; fstp float) in a naked helper that returns the stored float's bits.
// Slot numbers: the embedded object's vtable is the one its constructor stores at this+0x1EA (slots 1 / 15 counted from it, from the call displacements 0x04 / 0x3C); the receiver of slot 18 is
// the caller's `arg` object (receiver unknown slot 18, pops 2 from the two pushes). Global read: g_pSysInterface (0x006A8C64, pointer, once per branch). Verified in
// tests/lab/CElevatorHouse_Command.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// __fastcall(self): the float [self+0x72] * [0x0063FEE4] rounded to float exactly as the original's `fstp float ptr [esp]`; returns its bits.
__declspec(naked) uint32_t __fastcall CElevatorHouse_Command_Scale(const void* /*self*/) {
    __asm {
        fld  dword ptr [ecx + 72h]
        fmul dword ptr ds:[63FEE4h]
        push eax
        fstp dword ptr [esp]
        pop  eax
        ret
    }
}
} // namespace

uint32_t __fastcall CElevatorHouse_Command(void* self, void* /*edx*/, uint32_t cmd, void* arg) {
    using h2::rd;
    const uint16_t w = static_cast<uint16_t>(cmd);
    if (w == rd<uint16_t>(self, 0x1D2)) {
        if (rd<uint8_t>(self, 0x2B8) != 0) {
            void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t g = h2::callThis<uint32_t>(0x00424330, eng, arg);
            h2::callThis<void>(0x004D2770, self, g);
        }
        return 0;
    }
    if (w == rd<uint16_t>(self, 0x1D4)) {
        void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t g = h2::callThis<uint32_t>(0x00424330, eng, arg);
        h2::callThis<void>(0x004D2860, self, g);
        return 0;
    }
    void* const tab = static_cast<uint8_t*>(self) + 0x1EA;
    if (w == rd<uint16_t>(self, 0x296)) {
        h2::vcall<void>(tab, 1, arg);
        return 0;
    }
    if (w == rd<uint16_t>(self, 0x298)) {
        h2::vcall<void>(tab, 15, arg);
        return 0;
    }
    if (w == rd<uint16_t>(self, 0x29E)) {
        if (arg) {
            const uint32_t f = CElevatorHouse_Command_Scale(self);
            h2::vcall<void>(arg, 18, 0x00686AB0u, f);
        }
        return 0;
    }
    if (w == rd<uint16_t>(self, 0x2A2)) h2::wr<uint8_t>(self, 0x2B8, arg ? 1 : 0);
    return 0;
}

} // namespace h2::impl
