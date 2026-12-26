// ZItemWeapon vtable slot 209 (StartFire) -- 0x00477E50 -- like Fire (vf210) but returns a bool: "true" when nothing has to be sent, else sends the "start fire" ZMsg to this (vf71)
// and answers `this->vf204() && allowedByte`.
//
//   uint32_t __thiscall ZItemWeapon_vf209_StartFire(ZItemWeapon* this);      // plain RET; EAX: see below (the answer is in AL)
//
// o1 = this->vf203();                                            // vtable +0x32C; EAX = o1 at the next call
// r  = o1->vf195();                                              // vtable +0x30C, __thiscall, no stack args; only AL is tested
// if (AL(r) == 0) return (r & 0xFFFFFF00) | 1;                   // `mov al,1`: the other EAX bits stay the vf195 result's (leaky callee: see below)
// if (this->vf180() == 0) return 1;                              // vtable +0x2D0; the whole EAX tested, so EAX = 0 -> EAX = 1
// o2 = this->vf180();  if (AL(o2->vf115(0x00200074)) != 0) {     // vtable +0x1CC, 1 stack arg
//     o3 = this->vf180();  if (o3->vf257() == 1) return 1; }     // vtable +0x404; the whole EAX is compared with 1; `mov al,al` leaves EAX = 1
// frame (8 bytes, `sub esp,8`): local dword at frame+0 (E-8), the byte at frame+4 (E-4) = 1 (its three upper neighbours are never written);
// engine = [0x006A8C64]->0x98;  com = 0x00422270(engine);  local = 0;  com->vf34(0x00687584, &local);                  // vtable +0x88, RET 8
// vt = this->vtable;  id = 0x004206E0([0x006A8C64]->0x98 (re-read), 0x00687590, 0, 0x0068727C, 0xB93);               // RegisterZMsg: RET 0x10 (4 args)
// vt[0x11C/4](this, local, id, &byte);                           // RET 0xC; the 5th value pushed for RegisterZMsg (&byte, pushed first) is its third argument; result ignored
// r = this->vf204();                                             // vtable +0x330 (ZItemWeapon_vf204: `mov al,[ecx+0xEE]`), no args
// return ((r & 0xFFFFFF00) | (AL(r) != 0 ? 0xFF : 0)) & frame_dword_at_E-4;          // `neg al; sbb al,al; ... and eax,ecx` with ecx = the DWORD at E-4
// EAX AT THE RET: all the early exits are fully defined (above). The LAST path ANDs EAX with a dword whose upper three bytes the original never writes (stack garbage) and whose low
// byte is the "allowed" byte (1, or what the vf71 callee stored through &byte): its AL is well defined = (AL(r) != 0) ? byte : 0; bits 8..31 of the original are (r >> 8) & garbage,
// i.e. NOT reproducible. This reimplementation initialises the three bytes with 0, so it returns a clean bool (AL = 0/1, bits 8..31 = 0); callers can only rely on AL (the lab compares
// AL only on that one path and the full EAX on every other path). The dword is the local array, so a vf71 callee that stores through &byte still shows in AL.
// Callee-EAX: vf195 (receiver = the object returned by vf203: ANY class) has four leaky targets (0x00475600, 0x004787B0, 0x004BE150, 0x004BFC60: AL-only writes), so its result's bits
// 8..31 are the EAX AT THE CALL = o1: the call goes through a naked thunk that loads ECX = EAX = o1 and EDX = its vtable pointer (used by the `mov al,1` exit). vf204 on this is
// leaky (0x00475C20: `mov al,[ecx+0xEE]`, EAX bits 8..31 = the vf71 result at the call) but those bits are ANDed with the garbage dword above, so they are not preloaded.
// vf203, vf180 (receiver `this`), vf71, 0x004206E0 and 0x00422270 are non-leaky; vf115 / vf257 only have their value tested.
// g_pSysInterface (0x006A8C64, a global POINTER) is read twice. Verified in the function lab (tests/lab/ZItemWeapon_vf209_StartFire.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method without stack arguments that may return without writing all of EAX (RET 0)
__declspec(naked) uint32_t __stdcall ZItemWeapon_vf209_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn) {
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

uint32_t __fastcall ZItemWeapon_vf209_StartFire(void* self, void* /*edx*/) {
    const void* const o1 = h2::vcall<const void*>(self, 0x32C / 4);
    const uint32_t vt1 = h2::rd<uint32_t>(o1, 0);                                   // mov edx,[eax]
    const uint32_t fn1 = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt1)), 0x30C);
    const uint32_t r = ZItemWeapon_vf209_CallEax0(static_cast<uintptr_t>(fn1), ptrBits(o1), ptrBits(o1), vt1);
    if (static_cast<uint8_t>(r) == 0) return (r & 0xFFFFFF00u) | 1u;
    if (h2::vcall<uint32_t>(self, 0x2D0 / 4) == 0u) return 1u;
    const void* const o2 = h2::vcall<const void*>(self, 0x2D0 / 4);
    if (static_cast<uint8_t>(h2::vcall<uint32_t>(o2, 0x1CC / 4, 0x00200074u)) != 0) {
        const void* const o3 = h2::vcall<const void*>(self, 0x2D0 / 4);
        if (h2::vcall<uint32_t>(o3, 0x404 / 4) == 1u) return 1u;
    }
    uint32_t frame[2] = {0u, 0u};                                                   // the original's `sub esp,8` frame: [0] = the local dword, [1] = the byte (+ 3 unwritten bytes)
    const void* const e1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const com = h2::callThis<const void*>(0x00422270, e1);
    frame[0] = 0u;
    h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x00687584), &frame[0]);
    const void* const e2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    frame[1] = 1u;                                                                  // the byte = 1 (the three bytes above it read as 0 here, garbage in the original)
    const uint32_t id = h2::callThis<uint32_t>(0x004206E0, e2, ptrBits(h2::gaddr(0x00687590)), 0u, ptrBits(h2::gaddr(0x0068727C)), 0xB93u);
    const uint32_t loc = *reinterpret_cast<volatile uint32_t*>(&frame[0]);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, void*)>(static_cast<uintptr_t>(fn))(self, loc, id, &frame[1]);
    const uint32_t r330 = h2::vcall<uint32_t>(self, 0x330 / 4);
    const uint32_t ecx = *reinterpret_cast<volatile uint32_t*>(&frame[1]);
    const uint32_t al = (static_cast<uint8_t>(r330) != 0) ? 0xFFu : 0u;             // neg al ; sbb al,al
    return ((r330 & 0xFFFFFF00u) | al) & ecx;
}

} // namespace h2::impl
