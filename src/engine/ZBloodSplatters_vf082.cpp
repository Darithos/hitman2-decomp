// ZBloodSplatters vtable slot 82 -- 0x0044D800 -- register this object's id with a sub-object of the engine, then tail-jump to ZBoxPrimitive_vf210 (0x0044C180).
// (ZBloodStains_vf082 and ZBulletMarks_vf082 are the same code with another string; the three are held by the vtable of their own class only.)
//
//   uint32_t __thiscall ZBloodSplatters_vf082(ZBloodSplatters* this);        // RET 0 (0x0044C180 pops nothing); EAX = 0x0044C180's EAX
//
//   eng  = [[0x006A8C64] + 0x98];                                 // g_pSysInterface (POINTER global) -> engine object
//   obj  = 0x00422270(eng);                                       // __thiscall RET 0: `lea eax,[ecx+0x1C4B]; ret` (a sub-object of the engine), EDI
//   vt   = [obj];                                                 // EBX = the vtable pointer, read BEFORE the next call and used AFTER it
//   eng  = [[0x006A8C64] + 0x98];                                 // global RE-READ
//   id   = 0x00424310(eng, this);                                 // __thiscall, 1 stack arg (RET 4: `mov ecx,[ecx+4]; jmp 0x004283E0`); a `push 4` made before it stays on the stack
//   obj.vf24(&0x00685B14, id, 4);                                 // [vt+0x60] (read after the previous call), 3 stack args: (address of a global, id, 4); EAX at the call = id
//   return 0x0044C180(this);                                      // tail jump (ECX = this); EAX at the jump = the vf24 result
//
// The `push 4` is a stack argument of the slot-24 call (it is pushed before 0x00424310 and that callee pops only its own argument), so the vcall has THREE arguments.
// Callee-EAX: 0x00424310 / 0x00422270 write EAX on every path (audit_callee_eax: not leaky) but the preload is kept anyway; slot 24 of an unknown engine sub-object may return without
// writing EAX, and so may the tail target: both go through naked thunks that load ECX/EAX like the original.
// Global reads: 0x006A8C64 twice (a pointer, re-read after the first call); 0x00685B14 passed by ADDRESS (h2::gaddr).
// Not checkable by the lab: the class of the engine sub-object (its slot 24 is assumed RET 0xC: three pushed args), EDX at the calls.
// Verified in the function lab (tests/lab/ZBloodSplatters_vf082.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee without stack arguments (RET 0)
__declspec(naked) uint32_t __stdcall ZBloodSplatters_vf082_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ONE stack argument (RET 4 callee)
__declspec(naked) uint32_t __stdcall ZBloodSplatters_vf082_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// THREE stack arguments (a0 = the first C argument, pushed last)
__declspec(naked) uint32_t __stdcall ZBloodSplatters_vf082_CallEax3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        push dword ptr [esp + 24]
        mov  edx, [esp + 16]
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        call edx
        ret  24
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZBloodSplatters_vf082(void* self, void* /*edx*/) {
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00422270, eng);
    const uint32_t vt = h2::rd<uint32_t>(obj, 0);                                        // mov ebx,[edi]
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t id = ZBloodSplatters_vf082_CallEax1(h2::resolveCall(0x00424310), ptrBits(eng), ptrBits(obj), ptrBits(self));
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    const uint32_t r = ZBloodSplatters_vf082_CallEax3(fn, ptrBits(obj), id, ptrBits(h2::gaddr(0x00685B14)), id, 4u);
    return ZBloodSplatters_vf082_CallEax0(h2::resolveCall(0x0044C180), ptrBits(self), r);
}

} // namespace h2::impl
