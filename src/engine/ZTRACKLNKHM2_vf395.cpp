// ZTRACKLNKHM2 vtable slot 395 -- 0x0050C4D0 -- unless the scene's "HitmanDisabled" flag is set, pick a record pointer and two float parameters from the vf311 object's kind, create the
// 0x3FA track record (unless the object refuses with vf239) and register it with vf240.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf395(ZTRACKLNKHM2* this);        // plain RET; EAX = the flag, the vf239 result or the vf240 result (see below)
//
// sys = [g_pSysInterface 0x006A8C64]; com = __thiscall 0x00422270(dword[sys+0x98]);        // GetSceneCom: mov eax,[ecx+..]; ret
// flag = 0;  com.vf34(0x00688920 "HitmanDisabled", &flag);                                  // vtable +0x88, 2 stack args (name, int*); the callee writes through the pointer
// if (flag != 0) return flag;                                                              // EAX = the flag (mov eax,[esp+0xC] / test / jnz)
// P2 = 0x40A00000;
// obj = this.vf311();                                                                      // vtable +0x4DC, no args
// kindTwo = false;
// if (obj && (obj2 = obj.vf203()) && obj2.vf185() == 2) kindTwo = true;                    // +0x32C then +0x2E4, no args; the second result is compared as a FULL dword
// if (kindTwo) { f = [g].vf73("Z:\\code\\hitman2\\characters\\track...", 0x6BE);           // vtable +0x124 of g (RE-READ), 2 stack args, float result in ST0
//                 if (f > 0.5f) { e = this[0x783]; P1 = 0x41500000; } else { e = this[0x787]; P1 = 0x41400000; }  P2 = 0x41200000; }
// else         { f = [g].vf73(same string, 0x6CA);
//                 if (f > 0.5f) e = this[0x77B]; else e = this[0x77F];   P1 = 0x41000000; }        // "f > 0.5": FCOMP vs the float at 0x0063B864 + FNSTSW + TEST AH,0x41 ; JNZ => <=, or unordered
// r = this.vf239(-1);                                                                      // vtable +0x3BC, 1 stack arg
// if (AL(r) != 0 || e == 0) return r;                                                      // whole EAX of vf239
// p = cdecl 0x004DFA10(0x28);  rec = p ? __thiscall 0x00521910(p, 0x3FA, this, e, P1, P2) : 0;        // RET 20; ends in MOV EAX,ESI
// return this.vf240(rec);                                                                  // vtable +0x3C0, 1 stack arg
//
// EAX AT THE RET (callee-EAX rule, checked with tools/audit_callee_eax.py's leaky()): vf239 of ZTRACKLNKHM2 (0x004709E0) is a known partial-EAX callee: when the original returns its result
// the bits 8..31 are the EAX it had at the call, i.e. the vtable pointer [this] (`mov eax,[esi]` sits right before): naked preload thunk ZTRACKLNKHM2_vf395_CallEax1. vf203 / vf185 run on
// a pointer loaded from game memory (any class): some implementations of both slots (0x00403FE0, 0x00475790, 0x005D6090 / 0x00407130, 0x004567B0, 0x004BE000, ...) can return without writing
// EAX, so those two calls also go through a naked thunk with EAX = the receiver (the original does `mov edx,[eax]; mov ecx,eax; call`): the vf203 result is dereferenced and the vf185
// result compared with 2 as a full dword, so the entry EAX can matter. vf311 (0x00481080), vf240 (0x00470790), the COM slot 34 (result unused) and the system slot 73 (ST0) are not
// leaky or not used.
// x87: the float result of slot 73 is compared inside a naked thunk right after the call (`fcomp dword [0x0063B864]; fnstsw ax`), so the live FPU sees exactly the original's sequence.
// R2: `flag` lives in a 16-byte array of the original's frame layout (the flag at +4: the COM callee may write the 12 bytes from &flag; the two later slots are set before use).
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf395.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall virtual method with NO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf395_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf395_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// float f = fn(ecxv, a, b)  (__thiscall, 2 stack args, RET 8, float in ST0);  return !(f <= kbits || unordered):  fcomp dword [kbits] ; fnstsw ax ; test ah,0x41 ; 1 when it is zero
__declspec(naked) uint32_t __stdcall ZTRACKLNKHM2_vf395_CallFloatGt(uintptr_t fn, uint32_t ecxv, uint32_t a, uint32_t b, uint32_t kbits) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        fcomp dword ptr [esp + 20]
        fnstsw ax
        test ah, 0x41
        setz al
        movzx eax, al
        ret  20
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf395(void* self, void* /*edx*/) {
    volatile uint32_t frame[4] = {0u, 0u, 0u, 0u};          // [esp+8..+0x17] of the original: frame[1] = the flag ([esp+0xC]), frame[2] = P2 ([esp+0x10])
    void* sys = h2::gp(0x006A8C64);
    void* eng = h2::rdp(sys, 0x98);
    void* com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422270, eng)));
    frame[1] = 0u;
    h2::vcall<uint32_t>(com, 34, h2::gaddr(0x00688920), reinterpret_cast<volatile uint32_t*>(&frame[1]));
    const uint32_t flag = frame[1];
    if (flag != 0u) return flag;

    frame[2] = 0x40A00000u;
    void* obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 311)));
    bool kindTwo = false;
    if (obj != nullptr) {
        const uint32_t o2 = ZTRACKLNKHM2_vf395_CallEax0(slotFn(obj, 203), ptrBits(obj), ptrBits(obj));
        if (o2 != 0u) {
            const void* obj2 = reinterpret_cast<const void*>(static_cast<uintptr_t>(o2));
            const uint32_t k = ZTRACKLNKHM2_vf395_CallEax0(slotFn(obj2, 185), o2, o2);
            if (k == 2u) kindTwo = true;
        }
    }
    const uint32_t half = h2::g<uint32_t>(0x0063B864);
    uint32_t e, p1;
    void* s = h2::gp(0x006A8C64);
    if (kindTwo) {
        const uint32_t gt = ZTRACKLNKHM2_vf395_CallFloatGt(slotFn(s, 73), ptrBits(s), ptrBits(h2::gaddr(0x0068E0BC)), 0x6BEu, half);
        if (gt == 0u) { e = h2::rd<uint32_t>(self, 0x787); p1 = 0x41400000u; }
        else          { e = h2::rd<uint32_t>(self, 0x783); p1 = 0x41500000u; }
        frame[2] = 0x41200000u;
    } else {
        const uint32_t gt = ZTRACKLNKHM2_vf395_CallFloatGt(slotFn(s, 73), ptrBits(s), ptrBits(h2::gaddr(0x0068E0BC)), 0x6CAu, half);
        if (gt == 0u) e = h2::rd<uint32_t>(self, 0x77F);
        else          e = h2::rd<uint32_t>(self, 0x77B);
        p1 = 0x41000000u;
    }
    const uint32_t r = ZTRACKLNKHM2_vf395_CallEax1(slotFn(self, 239), ptrBits(self), h2::rd<uint32_t>(self, 0), 0xFFFFFFFFu);
    if ((r & 0xFFu) != 0u || e == 0u) return r;
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x28u);
    uint32_t rec = 0u;
    if (p != 0u) rec = h2::callThis<uint32_t>(0x00521910, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x3FAu, ptrBits(self), e, p1, frame[2]);
    return h2::vcall<uint32_t>(self, 240, rec);
}

} // namespace h2::impl
