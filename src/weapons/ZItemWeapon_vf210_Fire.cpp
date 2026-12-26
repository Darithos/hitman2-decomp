// ZItemWeapon vtable slot 210 (Fire) -- 0x00477D70 -- if the weapon's holder allows it, register the "fire" ZMsg and send it to this (vf71) with a local "allowed" byte.
//
//   uint32_t __thiscall ZItemWeapon_vf210_Fire(ZItemWeapon* this);          // plain RET; EAX: see below
//
// o1 = this->vf203();                                            // vtable +0x32C (ZItemWeapon: `mov eax,[ecx]; jmp [eax+0x2C4]`), result = an object; EAX = o1 at the next call
// r  = o1->vf195();                                              // vtable +0x30C, __thiscall, no stack args; only AL is tested
// if (AL(r) == 0) return r;                                      // EAX = the WHOLE result of vf195 (leaky callee: see below)
// if (this->vf180() == 0) return 0;                              // vtable +0x2D0 (ZItem_vf180: GeomRefToPtr(this->0x64)); the whole EAX tested, so EAX = 0
// o2 = this->vf180();   (a second call; its result is the receiver)
// if (AL(o2->vf115(0x00200074)) != 0) {                          // vtable +0x1CC, 1 stack arg
//     o3 = this->vf180();  if (o3->vf257() == 1) return 1;       // vtable +0x404, no stack args; the WHOLE EAX is compared with 1: EAX = 1 at the exit
// }
// frame (8 bytes, `sub esp,8`): local dword at frame+4 (E-4), a byte at frame+3 (E-5) = 1;
// engine = [0x006A8C64]->0x98;  com = 0x00422270(engine);                  // `lea eax,[ecx+0x1C4B]`, RET 0, full write: the scene COM object
// local = 0;  com->vf34(0x00687584, &local);                               // vtable +0x88, __thiscall, RET 8; result ignored
// vt = this->vtable;                                                       // `mov edi,[esi]` (read BEFORE RegisterZMsg, used after it)
// id = 0x004206E0([0x006A8C64]->0x98 (re-read), 0x00687578, 0, 0x0068727C, 0xB7B);   // RegisterZMsg: __thiscall, RET 0x10 (4 stack args); full EAX
// return vt[0x11C/4](this, local, id, &byte);                              // __thiscall, RET 0xC: the FIFTH value pushed for RegisterZMsg (&byte, pushed first) is NOT popped
//                                                                          // by it: it is the third argument of this call. The result stays in EAX.
// g_pSysInterface (0x006A8C64, a global POINTER) is read twice.  The addresses 0x00687584 / 0x00687578 / 0x0068727C are passed as ADDRESSES (h2::gaddr).
// EAX AT THE RET / callee-EAX (the audit, tools/audit_callee_eax.py): vf195 (receiver = the object returned by vf203: ANY class) has four leaky targets (0x00475600, 0x004787B0,
// 0x004BE150, 0x004BFC60: they can return after writing AL only), so its result's bits 8..31 are the EAX AT THE CALL, which is o1 (`mov edx,[eax]; mov ecx,eax`): the call goes
// through a naked thunk that loads ECX = EAX = o1 and EDX = its vtable pointer. vf203, vf180 (receiver `this`: ZItemWeapon / ZHM2ItemWeapon), vf71 (0x0043E460) and 0x004206E0 /
// 0x00422270 are non-leaky; vf115 / vf257 / vf195's later use only test the value.
// Verified in the function lab (tests/lab/ZItemWeapon_vf210_Fire.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method without stack arguments that may return without writing all of EAX (RET 0)
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf210_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZItemWeapon_vf210_Fire(void* self, void* /*edx*/) {
    const void* const o1 = h2::vcall<const void*>(self, 0x32C / 4);
    const uint32_t vt1 = h2::rd<uint32_t>(o1, 0);                                   // mov edx,[eax]
    const uint32_t fn1 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt1)), 0x30C);
    const uint32_t r = ZItemWeapon_vf210_CallEax0(static_cast<uintptr_t>(fn1), ptrBits(o1), ptrBits(o1), vt1);
    if (static_cast<uint8_t>(r) == 0) return r;
    if (h2::vcall<uint32_t>(self, 0x2D0 / 4) == 0u) return 0u;
    const void* const o2 = h2::vcall<const void*>(self, 0x2D0 / 4);
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(o2, 0x1CC / 4, 0x00200074u)) != 0) {
        const void* const o3 = h2::vcall<const void*>(self, 0x2D0 / 4);
        if (h2::vcall<uint32_t>(o3, 0x404 / 4) == 1u) return 1u;
    }
    alignas(4) uint8_t frame[8] = {};                                                          // the original's `sub esp,8` frame: [3] = the byte, [4..7] = the local dword
    const void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com = h2::callThis<const void*>(0x00422270, e1);
    h2::wr<uint32_t>(frame, 4, 0u);
    h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x00687584), reinterpret_cast<uint32_t*>(frame + 4));
    const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    frame[3] = 1;
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, e2, ptrBits(h2::gaddr(0x00687578)), 0u, ptrBits(h2::gaddr(0x0068727C)), 0xB7Bu);
    const uint32_t loc = *reinterpret_cast<volatile uint32_t*>(frame + 4);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
    return reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, void*)>(static_cast<uintptr_t>(fn))(self, loc, id, frame + 3);
}

} // namespace h2::impl
