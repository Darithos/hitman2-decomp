// ZSPOTLIGHTSQUARE vtable slot 55 -- 0x00443470 -- when this->+0x14 bit 0 is set: fetch a 0x44-byte record from the object behind g_pSysInterface+0x18A0 -> +0x18 (its slot 24) and
// pass pieces of it, plus two of the arguments, to two virtual methods of the first argument (slots 113 and 114).
//
//   uint32_t __thiscall ZSPOTLIGHTSQUARE_vf055(ZSPOTLIGHTSQUARE* this, void* a1, uint32_t a2, uint32_t a3, uint32_t a4);       // RET 0x10 (a2 is not used)
//
// al = this->+0x14 (byte);  if (!(al & 1)) return (callerEAX & 0xFFFFFF00) | al;      // `mov al,[ecx+0x14]` is the only EAX write on this path -> entryEax
// obj = [[g_pSysInterface+0x18A0]+0x18];  value = [[this+8]+0x68];
// char frame[0x44];  obj->vf24(value, frame);                                        // vtable +0x60, RET 8; the callee may write 0x44 bytes (the original's frame pointer lies 0x44 below
//                                                                                    // the return address: `sub esp,0x50` + `lea esi,[esp+0x18]` after three pushes, R2); result ignored
// a1->vf113(a3, a4, (float)frame[0x30], (float)frame[0x20], frame[0x40]);            // vtable +0x1C4, RET 0x14, result ignored. The two floats go through FLD m32 / FSTP m32 (a signalling
//                                                                                    // NaN comes out quieted: reproduced with the same x87 instructions)
// return a1->vf114(a3, a4, frame[0x2C], frame[0x24], frame[0x40]);                   // vtable +0x1C8, RET 0x14, RESULT RETURNED (pop edi; pop esi; pop ebx; add esp,0x50; ret 0x10)
// Callee-EAX: the result of a1->vf114 is returned unchanged. a1 is an argument pointer (any class), so a slot-114 method that returns without writing EAX (or only AL) hands back the EAX
// the original entered it with: EAX = frame[0x2C] (loaded for the push), ECX = a1, EDX = a1's vtable pointer. The call goes through the naked thunk ZSPOTLIGHTSQUARE_vf055_Call5 that preloads
// exactly these; the lab mock is a naked pass-through. Global read: 0x006A8C64 (g_pSysInterface, pointer, read once).
// Verified in tests/lab/ZSPOTLIGHTSQUARE_vf055.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a5..a1 ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- a __thiscall virtual method with FIVE stack arguments (RET 0x14) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSPOTLIGHTSQUARE_vf055_Call5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    __asm {
        push dword ptr [esp + 36]       // a5 (the last C argument is pushed first; each push moves ESP by 4 so the same offset reads the next one)
        push dword ptr [esp + 36]       // a4
        push dword ptr [esp + 36]       // a3
        push dword ptr [esp + 36]       // a2
        push dword ptr [esp + 36]       // a1
        mov  ecx, [esp + 28]            // ecxv  (fn is now at esp+24)
        mov  eax, [esp + 32]            // eaxIn
        mov  edx, [esp + 36]            // edxIn
        call dword ptr [esp + 24]       // fn (the address is read before the return address is pushed)
        ret  36
    }
}
} // namespace

uint32_t __fastcall ZSPOTLIGHTSQUARE_vf055(void* self, uint32_t entryEax, void* a1, uint32_t /*a2*/, uint32_t a3, uint32_t a4) {
    const uint32_t al = h2::rd<uint8_t>(self, 0x14);
    if (!(al & 1u)) return (entryEax & 0xFFFFFF00u) | al;
    uint8_t frame[0x44];
    const uint32_t frameAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame));
    {
        void* const obj = h2::rdp(h2::rdp(h2::gp(0x006A8C64), 0x18A0), 0x18);
        const uint32_t value = h2::rd<uint32_t>(h2::rdp(self, 0x08), 0x68);
        h2::vcall<uint32_t>(obj, 0x60 / 4, value, frameAddr);
    }
    uint32_t fa, fb;                                   // fld dword [frame+0x20] ; fstp dword [..]   /   fld dword [frame+0x30] ; fstp dword [..]
    __asm {
        lea  ecx, [frame]
        fld  dword ptr [ecx + 0x20]
        fstp dword ptr [fa]
        fld  dword ptr [ecx + 0x30]
        fstp dword ptr [fb]
    }
    const uint32_t f24 = h2::rd<uint32_t>(frame, 0x24);
    const uint32_t f2c = h2::rd<uint32_t>(frame, 0x2C);
    const uint32_t f40 = h2::rd<uint32_t>(frame, 0x40);
    h2::vcall<uint32_t>(a1, 0x1C4 / 4, a3, a4, fb, fa, f40);
    const uint32_t vt = h2::rd<uint32_t>(a1, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x1C8);
    return ZSPOTLIGHTSQUARE_vf055_Call5(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), f2c, vt, a3, a4, f2c, f24, f40);
}

} // namespace h2::impl
