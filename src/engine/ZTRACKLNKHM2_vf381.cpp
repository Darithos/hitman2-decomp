// ZTRACKLNKHM2 vtable slot 381 -- 0x0050AFB0 -- stop / re-aim the track: forward the four arguments (a clamped float among them) to 0x0046A700, register two string-id entries, and set the
// "no hit points" level on the linked objects (vf309 / vf308) with a value derived from a float of the system interface; finally clear this->0x75A and call vf408.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf381(ZTRACKLNKHM2* this, uint32_t a1, uint32_t a2, float a3, uint32_t a4);     // RET 0x10; EAX = 0 or the vf408 result
//
// if (this.vf337() == 0) return 0;                                       // vtable +0x544, no args; the full EAX is tested
// if (!(a3 < [0x0063B7E8])) a3 = 1.0f;                                   // fld a3 ; fcomp [k] ; test ah,5 ; jnp: only an ORDERED "less" keeps a3 (equal, greater, NaN -> 1.0f)
// 0x0046A700(this /*ECX*/, a1, a2, a3, a4);                              // __thiscall, 4 stack args (RET 0x10), result unused
// vt = this->vtable;                                                     // read here (edi), used for the vf72 call below
// r  = 0x00424310(([0x006A8C64])->0x98, this);                           // 1st read of the global (g_pSysInterface, POINTER, used unchecked); __thiscall, 1 stack arg
// r2 = 0x004206E0(([0x006A8C64])->0x98, 0x0068837C, 0, 0x0068E0BC, 0x3C4);  // 2nd read; 4 stack args (RET 0x10)
// r3 = this.vf383();                                                     // vtable +0x5FC, NO args (0x00463AB0 is RET 0). The `push eax` (r2) before it is an argument of vt[72]
// r4 = 0x00424330(([0x006A8C64])->0x98, r3);                             // 3rd read
// vt[72](this, r4, r2, r);                                               // vtable +0x120 of the vtable read EARLIER, 3 stack args (0x0043E420 is RET 0xC), result unused.
//                                                                        // The arguments are evaluated right to left: r, then r2, then vf383 + 0x00424330 for the first one.
// 2026-11-18: read before as vf383(r2) + vt[72](this, r4, r). The pops add up the same, so the lab (whose mocks shared the reading) passed; in the game this crashed three times
// (St. Petersburg and Shogun Showdown, EIP on the stack 001A01A0/A5, sessions ze-b-m1-stpetersburg-crash1, ze-d1-m6-shogun-on-crash1/2), and it is the old 'crash 3' of the 2113 test.
// for (slot, line) in ((309 /*0x4D4*/, 0x3D2), (308 /*0x4D0*/, 0x3DD)):     // two linked objects, same pattern each
//     o = this.vf[slot]();   if (o != 0) {
//         (slot 309: 0x00481420 / slot 308: 0x00481440)(this /*ECX*/);  this.vf305(o);                             // vtable +0x4C4
//         if (o.vf115(0x001007D2) /* AL */) {                             // vtable +0x1CC
//             vt_o = o->vtable;  s = [0x006A8C64] (4th / 5th read);  f = s.vf73(0x0068E0BC, line);                   // vtable +0x124 of s, float result in ST0
//             o.vt_o[207](_ftol(f * [0x00640844]));                       // fmul [k] ; call 0x005A145C (the CRT float->int, ST0 in, EAX out) ; push eax ; vtable +0x33C of o (read before the s call)
//         } }
// vt = this->vtable; this->0x75A = 0;  return vt[408](this /*ECX*/);      // vtable +0x660 (= ZTRACKLNKHM2_vf408), no args
//
// EAX AT THE RET: 0 (vf337 == 0) or the result of vf408 (a this-class method that writes the full EAX; tools/audit_callee_eax.py finds no leaky target for the this-class slots 337, 383, 72,
// 309, 305, 308, 408 and none of the direct callees 0x46A700, 0x424310, 0x4206E0, 0x424330, 0x481420, 0x481440, 0x5A145C leaks the entry EAX). The slot-73 call + fmul + _ftol runs in one naked
// thunk (ST0 flows from the callee into fmul and the CRT call at x87 precision, exactly as in the original); 0x005A145C is called for real. Slot 207 / 115 receivers are objects of any class, but
// their results are not used (AL tested for 115; the 207 result is overwritten).
// Global read: 0x006A8C64 (pointer, read three to five times). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf381.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// fld a ; fcomp b ; fnstsw ax  -> the x87 status word
inline uint32_t Vf381_Cmp(uint32_t a, uint32_t b) {
    uint32_t sw;
    __asm {
        fld   dword ptr [a]
        fcomp dword ptr [b]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    return sw;
}
// fn(ecx = ecxv, a, b) returns a float in ST0 ; fmul [0x00640844] ; call ftol (ST0 in, EAX out) ; returns EAX
__declspec(naked) uint32_t __stdcall Vf381_CallFmulFtol(uintptr_t fn, uint32_t ecxv, uint32_t a, uint32_t b, uintptr_t ftol) {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  ecx, [esp + 16]
        call dword ptr [esp + 12]
        fmul dword ptr ds:[0x00640844]
        call dword ptr [esp + 20]
        ret  20
    }
}
inline uint32_t Vf381_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf381_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }

// the two identical blocks: `o` is the object returned by vf309 / vf308 (non-null)
void Vf381_Link(void* self, void* o, uintptr_t directFn, uint32_t line) {
    h2::callThis<uint32_t>(directFn, self);
    h2::vcall<uint32_t>(self, 305, Vf381_Bits(o));
    if (h2::vcall<uint8_t>(o, 115, 0x001007D2u) != 0) {
        void* const sys = h2::gp(0x006A8C64);                                           // mov ecx,[0x6A8C64]
        const uint32_t vtS = h2::rd<uint32_t>(sys, 0);                                  // mov eax,[ecx]
        const uint32_t vtO = h2::rd<uint32_t>(o, 0);                                    // mov ebx,[edi]
        const uint32_t v = Vf381_CallFmulFtol(Vf381_Slot(vtS, 73), Vf381_Bits(sys), Vf381_Bits(h2::gaddr(0x0068E0BC)), line, h2::resolveCall(0x005A145C));
        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t)>(Vf381_Slot(vtO, 207))(o, v);
    }
}
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf381(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    if (h2::vcall<uint32_t>(self, 337) == 0) return 0u;
    const uint32_t sw = Vf381_Cmp(a3, h2::g<uint32_t>(0x0063B7E8));
    const uint32_t cc = (sw >> 8) & 0x05u;                                              // test ah,5 ; jnp: parity odd (C0 xor C2) keeps a3
    if (cc != 0x01u && cc != 0x04u) a3 = 0x3F800000u;
    h2::callThis<uint32_t>(0x0046A700, self, a1, a2, a3, a4);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                      // mov edi,[esi]
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, eng1, Vf381_Bits(self));
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004206E0, eng2, Vf381_Bits(h2::gaddr(0x0068837C)), 0u, Vf381_Bits(h2::gaddr(0x0068E0BC)), 0x3C4u);
    const uint32_t r3 = h2::vcall<uint32_t>(self, 383);
    void* const eng3 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r4 = h2::callThis<uint32_t>(0x00424330, eng3, r3);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(Vf381_Slot(vt, 72))(self, r4, r2, r);
    void* const o1 = h2::vcall<void*>(self, 309);
    if (o1) Vf381_Link(self, o1, 0x00481420, 0x3D2u);
    void* const o2 = h2::vcall<void*>(self, 308);
    if (o2) Vf381_Link(self, o2, 0x00481440, 0x3DDu);
    const uint32_t vtEnd = h2::rd<uint32_t>(self, 0);                                   // mov edx,[esi]
    h2::wr<uint32_t>(self, 0x75A, 0u);
    return reinterpret_cast<uint32_t(__thiscall*)(void*)>(Vf381_Slot(vtEnd, 408))(self);
}

} // namespace h2::impl
