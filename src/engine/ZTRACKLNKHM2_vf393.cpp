// ZTRACKLNKHM2 vtable slot 393 -- 0x0050ACA0 -- look up a geometry reference through a string-keyed query of the engine and, when found, switch the found object's mode (vf171) on and off again.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf393(ZTRACKLNKHM2* this, uint32_t geomRef, float f);          // RET 8; EAX = see below (callers read it)
//
// sys = [0x006A8C64]; eng = sys->0x98;                          // g_pSysInterface (global POINTER, used unchecked), read twice (here and after the query)
// q = 0x00422270(eng /*ECX*/);                                  // __thiscall, no stack arg: returns eng+0x1C4B, an embedded object (used as a pointer)
// uint32_t local = 0;                                           // the original's 4-byte stack slot (`push ecx`), passed by address
// q.vf34(0x00688920, &local);                                   // vtable +0x88, 2 stack args (RET 8): the callee may write the slot
// if (local != 0) return local;                                 // EAX = the slot's value
// obj = 0x00424330([[0x006A8C64]+0x98], geomRef);               // __thiscall, 1 stack arg; the global is READ AGAIN
// if (!obj) return 0;
// this.vf297();                                                 // vtable +0x4A4, no args, result unused
// r1 = obj.vf171(3, 0);                                         // vtable +0x2AC, 2 stack args (RET 8); EAX at the call = the vtable pointer of obj
// sw = x87 status word of (fld f ; fcomp [0x0063B7F0] ; fnstsw ax);
// if (f == const) { return obj.vf171(0, 0) }                    // EAX at the call = (r1 & 0xFFFF0000) | sw ; the vtable pointer is read again
// else return (r1 & 0xFFFF0000) | sw;                           // `test ah,0x44 ; jp`: C3 set and C2 clear = equal continues, all other cases (less, greater, unordered) leave
//
// EAX AT THE RET: (a) the slot value `local` (non-zero); (b) 0 when 0x00424330 returns null; (c) (r1 & 0xFFFF0000) | status word when the float is not equal to the constant;
// (d) the result of the second vf171 call. The vf171 receivers are objects of any class and 0x00486160 (one of the targets) can return without writing EAX, so both calls go through a naked
// thunk that preloads ECX / EAX / EDX like the original (EAX = vtable pointer, resp. (r1 & 0xFFFF0000) | sw); the x87 compare is executed on the live FPU in an __asm block
// (the status word reaches EAX). The float argument is handled as its raw 32 bits (FLD m32 of the stack slot).
// Callee-EAX: 0x00422270 (lea; ret) and 0x00424330 write the full EAX; the slot-34 and slot-297 results are not used.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf393.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// two stack arguments (RET 8): a, b (C++ order = top of stack first); ecx = ecxv, eax = eaxv, edx = edxv at the call
__declspec(naked) uint32_t __stdcall Vf393_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        mov  edx, [esp + 24]
        call dword ptr [esp + 12]
        ret  24
    }
}
inline uint32_t Vf393_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf393_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf393(void* self, void* /*edx*/, uint32_t geomRef, uint32_t fBits) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const q = h2::callThis<void*>(0x00422270, eng);
    uint32_t local = 0;                                                     // the original's one-dword slot
    h2::vcall<uint32_t>(q, 34, h2::gaddr(0x00688920), &local);
    if (local != 0) return local;
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng2, geomRef);
    if (!obj) return 0u;
    h2::vcall<uint32_t>(self, 297);
    const uint32_t objBits = Vf393_Bits(obj);
    const uint32_t vt1 = h2::rd<uint32_t>(obj, 0);                           // mov eax,[esi]
    const uint32_t r1 = Vf393_CallV2(Vf393_Slot(vt1, 171), objBits, vt1, h2::rd<uint32_t>(self, 0), 3u, 0u);
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);
    uint32_t sw;
    __asm {
        fld   dword ptr [fBits]
        fcomp dword ptr [kv]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t eaxNow = (r1 & 0xFFFF0000u) | sw;                         // fnstsw ax writes only AX
    const uint32_t cc = (sw >> 8) & 0x44u;                                   // test ah,0x44 ; jp: leave unless exactly one of C3 / C2 is set
    if (cc != 0x40u && cc != 0x04u) return eaxNow;
    const uint32_t vt2 = h2::rd<uint32_t>(obj, 0);                           // mov edx,[esi]
    return Vf393_CallV2(Vf393_Slot(vt2, 171), objBits, eaxNow, vt2, 0u, 0u);
}

} // namespace h2::impl
