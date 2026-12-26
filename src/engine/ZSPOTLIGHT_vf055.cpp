// ZSPOTLIGHT vtable slot 55 -- 0x00443040 -- when this->+0x14 bit 0 is set: fetch a 0x40-byte record from the object behind g_pSysInterface+0x18A0 -> +0x18 (its slot 23) and
// pass pieces of it, plus the arguments, to three virtual methods of the first argument (slots 110, 112, 111).
//
//   uint32_t __thiscall ZSPOTLIGHT_vf055(ZSPOTLIGHT* this, void* a1, uint32_t a2, uint32_t a3, uint32_t a4);       // RET 0x10
//
// if (!(this->+0x14 & 1)) return <caller's EAX unchanged>;                          // bit-0 test on the byte; no EAX write on this path -> entryEax
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];
// char frame[0x40];  obj->vf23(value, frame);                                       // vtable +0x5C, RET 8; the callee may write all 0x40 bytes (the original's `sub esp,0x40`, R2)
// flags = (this->+0x14 (dword, RE-READ after the call) >> 3) & 0xFFFFFF01;
// a1->vf110(a3, a4, a2, flags);                                                     // vtable +0x1B8, RET 0x10, result ignored
// a1->vf112(a3, a4, frame[0x2C], frame[0x24]);                                      // vtable +0x1C0, RET 0x10, result ignored
// return a1->vf111(a3, a4, frame[0x30], frame[0x20]);                               // vtable +0x1BC, RET 0x10, RESULT RETURNED
// Callee-EAX: the result of a1->vf111 is returned unchanged (`pop edi; pop esi; pop ebx; add esp,0x10; ret 0x10`). a1 is an argument pointer (any class), so a slot-111 method that
// returns without writing EAX (or only AL) hands back the EAX the original entered it with: EAX = frame[0x20] (loaded for the push), ECX = a1, EDX = a1's vtable pointer. The call goes
// through the naked thunk ZSPOTLIGHT_vf055_Call4 that preloads exactly these; the lab mock is a naked pass-through. The results of vf110 / vf112 / vf23 are not used.
// The early-exit path returns the caller's EAX (second parameter entryEax, filled by the hook stub). Global read: 0x006A8C64 (g_pSysInterface, pointer, read once).
// Verified in tests/lab/ZSPOTLIGHT_vf055.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a4 ; push a3 ; push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with FOUR stack arguments (RET 0x10) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSPOTLIGHT_vf055_Call4(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 32]       // a4 (the last C argument is pushed first; each push moves ESP by 4 so the same offset reads the next one)
        push dword ptr [esp + 32]       // a3
        push dword ptr [esp + 32]       // a2
        push dword ptr [esp + 32]       // a1
        mov  ecx, [esp + 24]            // ecxv  (fn is now at esp+20)
        mov  eax, [esp + 28]            // eaxIn
        mov  edx, [esp + 32]            // edxIn
        call dword ptr [esp + 20]       // fn (the address is read before the return address is pushed)
        ret  32
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHT_vf055(void* self, uint32_t entryEax, void* a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (!(h2::rd<uint8_t>(self, 0x14) & 1u)) return entryEax;
    uint8_t frame[0x40];
    const uint32_t frameAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame));
    {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x5C / 4, value, frameAddr);
    }
    const uint32_t flags = (h2::rd<uint32_t>(self, 0x14) >> 3) & 0xFFFFFF01u;
    h2::vcall<uint32_t>(a1, 0x1B8 / 4, a3, a4, a2, flags);
    h2::vcall<uint32_t>(a1, 0x1C0 / 4, a3, a4, h2::rd<uint32_t>(frame, 0x2C), h2::rd<uint32_t>(frame, 0x24));
    const uint32_t f20 = h2::rd<uint32_t>(frame, 0x20);
    const uint32_t f30 = h2::rd<uint32_t>(frame, 0x30);
    const uint32_t vt = h2::rd<uint32_t>(a1, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x1BC);
    return ZSPOTLIGHT_vf055_Call4(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), f20, vt, a3, a4, f30, f20);
}

} // namespace h2::impl
