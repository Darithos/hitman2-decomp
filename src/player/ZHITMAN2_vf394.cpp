// ZHITMAN2 vtable slot 394 -- 0x0051F200 -- when the "pending" byte at this->0xD87 is set and the system tick sys->0x38 is past this->0xD88: reset the time multiplier, register two message names, notify the objects
// and fetch/flag the object created by this->vf336. Several early exits leave different things in EAX (see below).
//
//   uint32_t __thiscall ZHITMAN2_vf394(ZHITMAN2* this);        // plain RET; EAX: see below (entryEax)
//
// if (this->0xD87 == 0) return (entryEax & 0xFFFFFF00);                        // `mov al,[esi+0xd87]; test al,al; jz end`: only AL is written (AL = 0) -> the CALLER's EAX in bits 8..31
// sys = [0x006A8C64];                                                          // g_pSysInterface (global POINTER, read unchecked; re-read before every use below, 8 reads in all)
// if (sys->0x38 <= this->0xD88 /*signed int compare*/) return sys;             // EAX = the sys pointer loaded for that compare
// this.vf258(0);                                                               // vtable +0x408, RET 4, result unused
// ([0x006A8C64])->0x193C = 0x3F800000;                                         // time multiplier := 1.0f
// b = this->0xB6D;  vt = this->vtable (read NOW, used for the vf71 call below);  h = ([0x006A8C64])->0x98;
// r1 = 0x004206E0(h, 0x0068882C, 0, 0x0068F2CC, 0x1F06);                       // RegisterZMsg: __thiscall, 4 stack args (RET 16); result = AX with junk above, passed on in full
// vt[+0x11C](this, this->0xC91 /*read after the call*/, r1, b);                // vtable +0x11C (slot 71), RET 12, result unused
// if (this->0xD8C != 0) return this->0xD8C;                                    // EAX = that dword
// o = ([0x006A8C64])->0x189C;
// if (o) {
//     o.vf71(2);                                                               // vtable +0x11C, RET 4, result unused
//     com = 0x00422270(([0x006A8C64])->0x98);                                  // GetSceneCom: lea eax,[ecx+0x1C4B]
//     int local = 0;  com.vf34(0x00686370, &local);                            // vtable +0x88, RET 8; `local` = the original's only stack slot (`push ecx`), the callee writes it
//     e = 0x00424330(([0x006A8C64])->0x98, local);                             // GeomRefToPtr, RET 4, full EAX, may be null
//     r2 = 0x004206E0(([0x006A8C64])->0x98, 0x00688B18, 0, 0x0068F2CC, 0x1F10);   // RET 16, sys re-read
//     if (e) e.vf72(e, r2, 0);                                                 // vtable +0x120, RET 12, result unused
// }
// r = this.vf336(0x0068F92C);                                                  // vtable +0x540, RET 4, EAX at the call = the vtable pointer of this
// this->0xD8C = r;
// p = 0x004242C0(([0x006A8C64])->0x98, r);                                     // SRefToPtr: __thiscall (ECX = the engine object, ignored by the callee), RET 4
// if (p) p->0x3C |= 0x20;
// return p;                                                                    // EAX = the 0x004242C0 result (0 when null)
//
// EAX AT THE RET: entryEax & 0xFFFFFF00 / the sys pointer / this->0xD8C / p. Callee-EAX: vf336 is a virtual method of this's class hierarchy that may return without writing EAX, which hands back the vtable pointer
// (EAX at the call, `mov eax,[esi]`) and that value is stored at this->0xD8C and passed to 0x004242C0: the call goes through a naked preload thunk and the lab mock of slot 336 is a naked pass-through that sometimes
// returns its entry EAX. 0x004242C0 begins with `mov eax,[0x6A8C64]` before its xor / tail jmp, so its result never depends on the EAX it is entered with (plain call). Every other virtual result is unused.
// Globals: 0x006A8C64 (read, pointer; the time multiplier at sys+0x193C is a WRITE through it); 0x0068882C / 0x0068F2CC / 0x00688B18 / 0x00686370 / 0x0068F92C are only passed by address.
// Verified in the function lab (tests/lab/ZHITMAN2_vf394.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf394_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
}

uint32_t __fastcall ZHITMAN2_vf394(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0xD87) == 0u) return entryEax & 0xFFFFFF00u;
    void* const sys0 = h2::gp(0x006A8C64);
    if (h2::rd<int32_t>(sys0, 0x38) <= h2::rd<int32_t>(self, 0xD88)) return u32(sys0);
    h2::vcall<uint32_t>(self, 258, 0u);
    h2::wr<uint32_t>(h2::gp(0x006A8C64), 0x193C, 0x3F800000u);
    const uint32_t b = h2::rd<uint32_t>(self, 0xB6D);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const void* const h1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x004206E0, h1, h2::gaddr(0x0068882C), 0u, h2::gaddr(0x0068F2CC), 0x1F06u);
    const uint32_t c91 = h2::rd<uint32_t>(self, 0xC91);
    const uintptr_t f71 = h2::rd<uint32_t>(ptr(vt), 0x11C);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(f71)(self, c91, r1, b);
    const uint32_t d8c = h2::rd<uint32_t>(self, 0xD8C);
    if (d8c != 0u) return d8c;
    void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (o != nullptr) {
        h2::vcall<uint32_t>(o, 71, 2u);
        const void* const h2p = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const void* const com = h2::callThis<const void*>(0x00422270, h2p);
        uint32_t local = 0u;
        h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00686370), &local);
        const uint32_t id = local;
        const void* const h3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t e = h2::callThis<uint32_t>(0x00424330, h3, id);
        const void* const h4 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r2 = h2::callThis<uint32_t>(0x004206E0, h4, h2::gaddr(0x00688B18), 0u, h2::gaddr(0x0068F2CC), 0x1F10u);
        if (e != 0u) h2::vcall<uint32_t>(ptr(e), 72, e, r2, 0u);
    }
    const uint32_t vt2 = h2::rd<uint32_t>(self, 0);
    const uintptr_t f336 = h2::rd<uint32_t>(ptr(vt2), 0x540);
    const uint32_t r = ZHITMAN2_vf394_CallEax1(f336, u32(self), vt2, u32(h2::gaddr(0x0068F92C)));
    h2::wr<uint32_t>(self, 0xD8C, r);
    const void* const h5 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t p = h2::callThis<uint32_t>(0x004242C0, h5, r);
    if (p != 0u) h2::wr<uint32_t>(ptr(p), 0x3C, h2::rd<uint32_t>(ptr(p), 0x3C) | 0x20u);
    return p;
}

} // namespace h2::impl
