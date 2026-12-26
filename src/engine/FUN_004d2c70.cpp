// FUN_004d2c70 -- 0x004D2C70 -- elevator-panel method (slot 27 of the vtable that starts at 0x00653030, data reference 0x0065309C; vtable start inferred from the table layout; no direct caller):
// register a "ZGEOM action" (a context-menu/use action: AddCUIAction, PS2 name AddCUIAction(ZGEOM*, char const*, char const*, int, unsigned short, unsigned int, int, int)) for this object.
//
//   uint32_t __thiscall FUN_004d2c70(void* this);       // plain RET, no stack argument; EAX = the EAX that 0x0049DB40 leaves
//
//   engine = [[g_pSysInterface 0x006A8C64] + 0x98];  e = [this+0x84];
//   r1 = 0x00424310(engine, [this+0x6E]);                // __thiscall, ONE stack argument (RET 4); the two constants 0x64 and 0x32 pushed before it stay on the stack for the next call
//   return 0x0049DB40(ECX = [this+0x6E] (re-read), EDX = e, stack: e, 6, (uint16_t)[this+0x72], r1, 0x64, 0x32);   // RET 0x18: six stack arguments
//
// Nested-call reading (the arity trap): `push 0x32 ; push 0x64 ; push eax ; call 0x00424310` is a ONE-argument call (0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0`, whose paths end in RET 4); the
// 0x32 and 0x64 are the 5th and 6th arguments of 0x0049DB40 (RET 0x18, reads [esp+0x24]/[esp+0x28] after four register saves), pushed early by the compiler. The PS2 name of 0x0049DB40 agrees (8 parameters:
// two in registers here). The same push pattern appears in 4 other callers (0x004D61F8, ...).
// 0x0049DB40 takes ECX AND EDX as inputs (EDX = [this+0x84], copied to EBX) and may return with EAX untouched on its `call eax` path: the original's EAX at the call is r1, so the call goes through
// a naked thunk (F2C70_Call) that loads ECX, EDX, EAX and pushes the six arguments like the original; the lab mock is a naked pass-through that logs ECX, EDX, the entry EAX and all six arguments
// and sometimes returns its entry EAX.
// Verified in the function lab (tests/lab/FUN_004d2c70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov edx,edxv ; mov eax,eaxv ; push s5 ; push s4 ; push s3 ; push s2 ; push s1 ; push s0 ; call fn      (RET 0x18 callee pops the six stack arguments)
__declspec(naked) uint32_t __stdcall F2C70_Call(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/,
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

uint32_t __fastcall FUN_004d2c70(void* self, void* /*edx*/) {
    const uint32_t a = h2::rd<uint32_t>(self, 0x6E);
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t e = h2::rd<uint32_t>(self, 0x84);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, engine, a);
    const uint32_t ecx2 = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x72);
    return F2C70_Call(h2::resolveCall(0x0049DB40), ecx2, e, r1, e, 6u, w, r1, 0x64u, 0x32u);
}

} // namespace h2::impl
