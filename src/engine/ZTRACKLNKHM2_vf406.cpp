// ZTRACKLNKHM2 vtable slot 406 -- 0x0050C110 -- store the track object's geometry reference, remember its type-0x11 data (or -1) and register a string-id based entry through 0x004FE9F0.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf406(ZTRACKLNKHM2* this, uint32_t geomRef);          // RET 4; EAX = result of 0x004FE9F0
//
// this->0x76A = 0;  this->0x762 = geomRef;
// obj = 0x00424330(([0x006A8C64] /* 1st read; g_pSysInterface, global POINTER */)->0x98 /*ECX*/, geomRef);       // __thiscall, 1 stack arg; the result is used UNCHECKED (null would crash)
// if (obj.vf115(0x00200006) /* AL */) this->0x766 = obj.vf164(0x11);          // vtable +0x1CC / +0x290, 1 stack arg each; the FULL EAX of vf164 is stored; EAX at that call = the vtable pointer of obj
// else                                this->0x766 = 0xFFFFFFFF;
// this.vf405(1);                                                               // vtable +0x654 (= ZTRACKLNKHM2_vf405), result unused
// eng = ([0x006A8C64] /* 2nd read */)->0x98;  (dead load: [eng+0xAE0] -> a stack slot never read);  o = eng->0xAE0;     // the pointer is read twice, only the second read is used
// r1 = o.vf0(0x0068734C, 0x0068E1E8);   // vtable +0 of o, 2 stack args (RET 8); EAX at the call = eng, EDX = the vtable pointer
// r2 = o.vf0(0x0068734C, 0x0068E1E8);   // the vtable pointer of o is READ AGAIN; EAX at the call = that vtable pointer
// return 0x004FE9F0(this /*ECX*/, r2 /*EDX*/, r1, 0xC, 0, 0, 0, 0x10E);         // __fastcall-like (ecx, edx, 6 stack args, RET 0x18)
//
// EAX AT THE RET: the result of 0x004FE9F0 (writes the full EAX on every path; tools/audit_callee_eax.py). Callee-EAX of the others: 0x00424330 (full EAX); slot 164 is called on an object of
// ANY class and 0x0043D0D0 / 0x00422730 / 0x0046F140 can return without writing EAX while the result is STORED, so it goes through a naked preload thunk (ECX / EAX / EDX like the
// original); the two slot-0 calls (string-id lookup, 0x00403FE0 leaks EAX) likewise. The lab mocks are naked EAX pass-throughs. The vf405 result is unused.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf406.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv, eax = eaxv, edx = edxv, ONE stack argument (RET 4)
__declspec(naked) uint32_t __stdcall Vf406_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall Vf406_CallV2(uintptr_t fn, uint32_t ecxv, uint32_t eaxv, uint32_t edxv, uint32_t a, uint32_t b) {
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
inline uint32_t Vf406_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf406_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZTRACKLNKHM2_vf406(void* self, void* /*edx*/, uint32_t geomRef) {
    h2::wr<uint32_t>(self, 0x76A, 0u);
    h2::wr<uint32_t>(self, 0x762, geomRef);
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng1, geomRef);
    const uint32_t objBits = Vf406_Bits(obj);
    const uint32_t vtO1 = h2::rd<uint32_t>(obj, 0);                                   // mov edx,[edi]
    if (h2::vcall<uint8_t>(obj, 115, 0x00200006u) != 0) {
        const uint32_t vtO2 = h2::rd<uint32_t>(obj, 0);                               // mov eax,[edi]
        h2::wr<uint32_t>(self, 0x766, Vf406_CallV1(Vf406_Slot(vtO2, 164), objBits, vtO2, vtO1, 0x11u));
    } else {
        h2::wr<uint32_t>(self, 0x766, 0xFFFFFFFFu);
    }
    h2::vcall<uint32_t>(self, 405, 1u);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    volatile uint32_t deadSlot = h2::rd<uint32_t>(eng, 0xAE0);                        // mov edx,[ecx+0xae0] -> [esp+0x24] (never read again)
    (void)deadSlot;
    void* const o = h2::rdp(eng, 0xAE0);                                              // mov edi,[eax+0xae0]
    const uint32_t oBits = Vf406_Bits(o);
    const uint32_t cA = Vf406_Bits(h2::gaddr(0x0068734C));
    const uint32_t cB = Vf406_Bits(h2::gaddr(0x0068E1E8));
    const uint32_t vt1 = h2::rd<uint32_t>(o, 0);                                      // mov edx,[edi]
    const uint32_t r1 = Vf406_CallV2(Vf406_Slot(vt1, 0), oBits, Vf406_Bits(eng), vt1, cA, cB);   // mov eax,ecx (= eng)
    const uint32_t vt2 = h2::rd<uint32_t>(o, 0);                                      // mov eax,[edi]: read again
    const uint32_t r2 = Vf406_CallV2(Vf406_Slot(vt2, 0), oBits, vt2, vt1, cA, cB);
    return reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(h2::resolveCall(0x004FE9F0))(
        self, r2, r1, 0xCu, 0u, 0u, 0u, 0x10Eu);
}

} // namespace h2::impl
