// ZEngineDataBase::HandleLoadGameFailure -- 0x0041F160 -- report a failed load to the global-com object, clear the load state and finish with a tail jump to 0x00423560.
//
//   uint32_t __thiscall ZEngineDataBase_HandleLoadGameFailure(ZEngineDataBase* this);     // RET, no stack arguments; EAX = the result of 0x00423560 (tail call), see below
//
// sys = [0x006A8C64];                                          // g_pSysInterface (global POINTER, used unchecked)
// com = 0x00422260(sys->0x98);                                 // GetGlobalCom (`mov eax,[0x006A8C84]; ret`: writes EAX, ignores ECX), the engine object is passed in ECX
// com.vf26(0x0068459C, 1, 0);                                  // `call [edx+0x68]`, __thiscall, 3 stack arguments (pushed 0,1,0x68459C), RET 0xC, result ignored
// this->0xBAA = 0 (byte);
// sys = [0x006A8C64];                                          // re-read after the calls
// sys->0x18A8 = 0 (dword);
// r1 = 0x0041CD80(this);  r2 = 0x0041CC70(this, 0x00684590);   // __thiscall, RET 0 / RET 4
// return 0x00423560(this);                                     // `jmp 0x423560` with ECX = this: a tail call, EAX = its EAX
//
// EAX CHAIN (callee-EAX): EAX at the tail jump is the result of 0x0041CC70, whose entry EAX is the result of 0x0041CD80, whose entry EAX is `sys` (`mov eax,[0x006A8C64]`); a callee that returns
// without writing EAX would hand that chain through, so the three calls go through naked thunks preloading ECX/EAX like the original (static check: all three callees write EAX on every path,
// the thunks make it independent of that). The tail target 0x00423560 is called (not jumped to) with the same registers; the lab mocks it at the `jmp` site.
// NOT checked by the lab: EDX at the calls (the original leaves whatever the previous call left), the stack depth seen by 0x00423560 (one extra return address), the real bodies of the callees
// (all mocked).
// Global reads: 0x006A8C64 twice (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZEngineDataBase_HandleLoadGameFailure.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; call fn      (original __thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall HandleLoadGameFailure_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ecx = ecxv ; eax = eaxIn ; push a1 ; call fn      (original __thiscall callee with ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall HandleLoadGameFailure_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_HandleLoadGameFailure(void* self, void* /*edx*/) {
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, engine)));
    h2::vcall<uint32_t>(com, 26, bits(h2::gaddr(0x0068459C)), 1u, 0u);
    h2::wr<uint8_t>(self, 0xBAA, 0);
    void* const sys2 = h2::gp(0x006A8C64);
    h2::wr<uint32_t>(sys2, 0x18A8, 0u);
    const uint32_t r1 = HandleLoadGameFailure_Call0(h2::resolveCall(0x0041CD80), bits(self), bits(sys2));
    const uint32_t r2 = HandleLoadGameFailure_Call1(h2::resolveCall(0x0041CC70), bits(self), r1, bits(h2::gaddr(0x00684590)));
    return HandleLoadGameFailure_Call0(h2::resolveCall(0x00423560), bits(self), r2);
}

} // namespace h2::impl
