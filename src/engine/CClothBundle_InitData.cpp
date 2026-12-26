// CClothBundle_InitData -- 0x004CBCF0 -- clothbundle.cpp: store the argument at this+0x74 and register a "ZGEOM action" (AddCUIAction-style context-menu action) for the bundle.
// Sibling of FUN_004d2c70 / FUN_004cb430 (same 0x0049DB40 call shape).
//
//   uint32_t __thiscall CClothBundle_InitData(void* this, uint32_t value);       // RET 4; EAX = the EAX that 0x0049DB40 leaves (full)
//
//   a = [this+0x6E]; e = [this+0x7C]; [this+0x74] = value;  engine = [[g_pSysInterface 0x006A8C64] + 0x98];
//   r1 = 0x00424310(engine, a);                                       // __thiscall, ONE stack argument (RET 4 through its tail jump); the pushes 0xC8 and 0x64 stay on the stack for the next call
//   return 0x0049DB40(ECX = [this+0x6E] (re-read), EDX = e, stack: e, 4, (uint16_t)[this+0x72], r1, 0x64, 0xC8);    // RET 0x18: six stack arguments
//
// Nested-call reading (the arity trap): `push 0xC8 ; ... push 0x64 ; push ecx ; call 0x00424310` is a ONE-argument call (0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0`, RET 4 on every path);
// 0xC8 and 0x64 are the 6th and 5th stack arguments of 0x0049DB40 (RET 0x18).
// 0x0049DB40 takes ECX AND EDX (EDX = e, copied to EBX) and can return with EAX untouched on its `call eax` path: EAX at the call is the zero-extended word (`xor eax,eax ; mov ax,[this+0x72]`),
// so the call goes through a naked thunk (CIDATA_Call) that loads ECX, EDX, EAX and pushes the six arguments like the original (the lab mock is a naked pass-through).
// Size 68. Verified in the function lab (tests/lab/CClothBundle_InitData.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov edx,edxv ; mov eax,eaxv ; push s5 ; push s4 ; push s3 ; push s2 ; push s1 ; push s0 ; call fn      (RET 0x18 callee pops the six stack arguments)
__declspec(naked) uint32_t __stdcall CIDATA_Call(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/,
                                                  uint32_t /*s3*/, uint32_t /*s4*/, uint32_t /*s5*/) {
    __asm {
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        mov  ecx, [esp + 32]
        mov  edx, [esp + 36]
        mov  eax, [esp + 40]
        call dword ptr [esp + 28]
        ret  40
    }
}
} // namespace

uint32_t __fastcall CClothBundle_InitData(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t e = h2::rd<uint32_t>(self, 0x7C);
    h2::wr<uint32_t>(self, 0x74, value);
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, engine, a);
    const uint32_t ecx2 = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x72);
    return CIDATA_Call(h2::resolveCall(0x0049DB40), ecx2, e, w, e, 4u, w, r1, 0x64u, 0xC8u);
}

} // namespace h2::impl
