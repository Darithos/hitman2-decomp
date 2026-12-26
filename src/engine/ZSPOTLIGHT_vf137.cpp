// ZSPOTLIGHT vtable slot 137 -- 0x004430D0 -- like slot 138 (0x00443140) but the argument goes to record offset 0x1C, and it ends with a virtual call on this.
//
//   uint32_t __thiscall ZSPOTLIGHT_vf137(ZSPOTLIGHT* this, uint32_t arg);       // RET 4; EAX = the result of this->vf131(1)
//
// this->vf139();                                                  // vtable +0x22C, __thiscall, no stack args, result ignored
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];
// char frame[0x40];  obj->vf23(value, frame);                     // vtable +0x5C, RET 8: fills the record (the callee may write all 0x40 bytes: the original's `sub esp,0x40`, R2)
// *(uint32_t*)(frame+0x1C) = arg;
// obj' = [[g_pSysInterface+0x18A0]+0x18]  (global and chain RE-READ after the call);  value' = [[this+8]+0x68]
// obj'->vf30(value', frame);                                      // vtable +0x78, RET 8, result ignored (EAX is overwritten by the next load)
// return this->vf131(1);                                          // vtable +0x20C, __thiscall, one stack argument (RET 4), result returned (pop esi; add esp,0x40; ret 4)
// Callee-EAX: the result of this->vf131(1) is returned unchanged. A slot-131 method of any class in the hierarchy may return without writing EAX (or only AL), so the original then
// returns the EAX it entered with: EAX = this' vtable pointer (mov eax,[esi]) and ECX = this at the call. The call goes through the naked thunk ZSPOTLIGHT_vf137_Call1 that preloads
// ECX and EAX (EDX is whatever the previous callee left: not modelled, no callee reads it); the lab mock is a naked pass-through. The slot-139, slot-23 and slot-30 results are not used.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, read twice). Verified in tests/lab/ZSPOTLIGHT_vf137.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSPOTLIGHT_vf137_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]       // arg
        mov  ecx, [esp + 12]            // ecxv  (the push moved ESP by 4: fn is now at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn (the address is read before the return address is pushed)
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHT_vf137(void* self, void* /*edx*/, uint32_t arg) {
    uint8_t frame[0x40];
    const uint32_t frameAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame));
    h2::vcall<uint32_t>(self, 0x22C / 4);
    {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x5C / 4, value, frameAddr);
    }
    h2::wr<uint32_t>(frame, 0x1C, arg);
    {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x78 / 4, value, frameAddr);
    }
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x20C);
    return ZSPOTLIGHT_vf137_Call1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vt, 1u);
}

} // namespace h2::impl
