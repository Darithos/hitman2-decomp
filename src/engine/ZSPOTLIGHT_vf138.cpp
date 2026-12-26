// ZSPOTLIGHT vtable slot 138 -- 0x00443140 -- notify this (vtable slot 139), fetch a 0x40-byte record from the object that g_pSysInterface+0x18A0 -> +0x18 points at (its slot 23),
// store the argument into the record at +0x18 and hand the record back to the same object (its slot 30).
//
//   uint32_t __thiscall ZSPOTLIGHT_vf138(ZSPOTLIGHT* this, uint32_t arg);       // RET 4; EAX = the result of the last virtual call (slot 30 of the object behind the global)
//
// this->vf139();                                                  // vtable +0x22C, __thiscall, no stack args, result ignored
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];
// char frame[0x40];  obj->vf23(value, frame);                     // vtable +0x5C, RET 8: fills the frame (the callee may write all 0x40 bytes: the original's `sub esp,0x40`, R2)
// *(uint32_t*)(frame+0x18) = arg;
// obj' = [[g_pSysInterface+0x18A0]+0x18]  (the global and the whole chain are RE-READ after the call);  value' = [[this+8]+0x68]
// return obj'->vf30(value', frame);                               // vtable +0x78, RET 8
// Callee-EAX: the result of vf30 is returned unchanged (`pop esi; add esp,0x40; ret 4`), and obj is a pointer loaded from memory (any class), so a slot-30 method that returns
// without writing EAX (or writes only AL) hands back the EAX it was entered with: at the call EAX = obj's vtable pointer (mov eax,[ecx]), ECX = obj, EDX = value'. The call goes through the naked
// thunk ZSPOTLIGHT_vf138_Call that preloads exactly these registers; the lab mock is a naked pass-through that sometimes returns its entry EAX. The results of vf139 and vf23 are overwritten/ignored.
// Global read: 0x006A8C64 (g_pSysInterface, pointer, read twice). Verified in tests/lab/ZSPOTLIGHT_vf138.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push frame ; push value ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSPOTLIGHT_vf138_Call(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t value, uint32_t frame) {
    __asm {
        push dword ptr [esp + 24]       // frame (the last C argument is pushed first)
        push dword ptr [esp + 24]       // value
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn (the address is read before the return address is pushed)
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHT_vf138(void* self, void* /*edx*/, uint32_t arg) {
    uint8_t frame[0x40];
    const uint32_t frameAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame));
    h2::vcall<uint32_t>(self, 0x22C / 4);
    {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x5C / 4, value, frameAddr);
    }
    h2::wr<uint32_t>(frame, 0x18, arg);
    void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x78);
    return ZSPOTLIGHT_vf138_Call(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), vt, value, value, frameAddr);
}

} // namespace h2::impl
