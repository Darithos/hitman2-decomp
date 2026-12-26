// ZOMNILIGHT vtable slot 140 -- 0x004437F0 -- call this->vf139, then fetch a 0x2C-byte frame from the object at g_pSysInterface+0x18A0 -> +0x18 (vtable slot 0x58), patch the
// float argument into frame+0x20 and hand the frame back to the same object (vtable slot 0x70).
//
//   uint32_t __thiscall ZOMNILIGHT_vf140(ZOMNILIGHT* this, uint32_t arg);       // RET 4; EAX = the result of the LAST virtual call (slot 0x70), in full
//
// this->vf139();                                                  // [this]+0x22C, __thiscall, no stack args (RET 0 in every class of the hierarchy), result ignored
// char frame[0x2C];                                               // the original's `sub esp,0x2C`: the callee may write all of it (R2)
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];
// obj->vt[0x58](value, frame);                                    // __thiscall, RET 8; EAX at the call = obj's vtable pointer (mov eax,[ecx])
// *(uint32_t*)(frame+0x20) = arg;                                 // the argument (the float's bits) is stored AFTER the first call
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];   // everything is RE-READ (g_pSysInterface, the +0x18A0 pointer, +0x18, the vtable, this+8, +0x68)
// return obj->vt[0x70](value, frame);                             // callee RET 8; result stays in EAX
// Callee-EAX: the receiver of slots 0x58/0x70 is a loaded pointer (any class); the static audit finds no leaky target among the known classes, but the class is not known, so
// both calls go through a naked thunk that preloads ECX (= obj), EAX (= vtable pointer, like `mov eax,[ecx]`) and EDX (= value) exactly like the original; the lab mock is a naked
// pass-through that sometimes returns without writing EAX. ESP/EBP/the register state of the callee-saved registers are unaffected.
// Global read: 0x006A8C64 (pointer, read twice: once per call pair). Verified in the function lab (tests/lab/ZOMNILIGHT_vf140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a2(frame) ; push a1(value) ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (RET 8) that may leave EAX alone.
__declspec(naked) uint32_t __stdcall Omni_CallVt2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1 (the arguments moved 4 bytes up with the first push)
        mov  ecx, [esp + 16]            // ecxv  (two pushes: the arguments now start at esp+12)
        mov  eax, [esp + 20]            // eaxIn
        mov  edx, [esp + 24]            // edxIn
        call dword ptr [esp + 12]       // fn
        ret  24
    }
}
} // namespace

uint32_t __fastcall ZOMNILIGHT_vf140(void* self, void* /*edx*/, uint32_t arg) {
    uint8_t frame[0x2C];
    h2::vcall<uint32_t>(self, 0x22C / 4);                                                   // result ignored (the original overwrites EAX next)
    {
        const void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t vt = h2::rd<uint32_t>(obj, 0);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x58);
        Omni_CallVt2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), vt, value, value, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame)));
    }
    h2::wr<uint32_t>(frame, 0x20, arg);
    const void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);
    const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x70);
    return Omni_CallVt2(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), vt, value, value, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame)));
}

} // namespace h2::impl
