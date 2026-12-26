// FUN_00402950 -- 0x00402950 -- reftab.cpp (queue module; a debug-trace / thread-priority helper chain of low-address code): run a fixed sequence of five helper calls on `this`, the current thread's
// handle and two constants, then tail-jump to 0x00402C70 (which returns to OUR caller).
//
//   uint32_t __thiscall FUN_00402950(void* this);        // plain RET (the tail target's `ret`), no stack argument; EAX = the tail target's EAX (see the EAX chain below)
//
//   0x00402A50();                                        // `call 0x00402a50` with ECX = this untouched (the callee does not read ECX first; passed anyway), no arguments, plain RET; result unused
//   0x00402E90(this, 0x004029A0);                        // __fastcall: ECX = this, EDX = 0x004029A0 (it stores EDX in the global 0x006A5850), plain RET; result unused
//   0x00402F30([[this]+0xC]);                            // `mov eax,[esi] ; mov ecx,[eax+0xC] ; call`: __thiscall on the member at +0xC of the object this[0] points to, no stack args, plain RET
//   h = GetCurrentThread();                              // `call [0x0063B188]` (IAT slot, __stdcall, no arguments): EAX = the pseudo-handle
//   r1 = 0x00403340(h, [this+4], 0x14);                  // __fastcall: ECX = h, EDX = [this+4], one stack argument 0x14 (callee pops it: RET 4); EAX at the call = h (callee-EAX rule: preload thunk)
//   r2 = 0x00403060([[this]+0xC], 8);                    // __fastcall: ECX = [[this]+0xC] (re-read), EDX = 8, plain RET; EAX at the call = r1 (preload thunk)
//   jmp 0x00402C70                                       // tail jump (E9): `pop esi ; jmp`: the target (`dec [0x6A5848] ; jnz ret ; ...`) may return without writing EAX -> EAX = r2 (preload thunk)
//
// EAX chain: the result of the five earlier calls is overwritten (`mov eax,[esi]` before the third call, the API's EAX before the fifth); the function's EAX is 0x00402C70's EAX, which is r2
// (0x00403060's EAX) on its short path, which in turn can be r1 (0x00403340's EAX), which can be the pseudo-handle h. Every link in that chain is entered through a naked preload thunk.
// The tail jump is written as a call + return of its EAX (the target is a plain-RET, no-argument function that ignores ECX and the stack beyond the return address: 22 bytes; the original
// POPs ESI before the jump, so the stack the target sees is the caller's): ECX at the jump is whatever 0x00403060 left in it, which the target never reads.
// Slots / conventions decided from the asm of the callees (RET n and the registers each reads first): 0x00402E90 reads EDX and ECX, 0x00403340 reads ECX, EDX and one stack argument (RET 4),
// 0x00403060 reads ECX and EDX (plain RET: it ends in `add esp,0x14c ; ... ret`), 0x00402F30 reads ECX (ends `add esp,0x294 ; jmp 0x00402C70`), no direct caller (the only xref is 0x00402920 inside the neighbouring routine).
// Verified in the function lab (tests/lab/FUN_00402950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// fn(ecx, edx, one stack argument popped by the callee, EAX = eaxv)
__declspec(naked) uint32_t __stdcall F402950_Call3340(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// fn(ecx, edx, EAX = eaxv), no stack argument, plain RET
__declspec(naked) uint32_t __stdcall F402950_Call3060(uint32_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  edx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
// fn(EAX = eaxv), no arguments, plain RET (ECX/EDX are whatever; the target ignores them)
__declspec(naked) uint32_t __stdcall F402950_CallTail(uint32_t /*fn*/, uint32_t /*eaxv*/) {
    __asm {
        mov  eax, dword ptr [esp + 8]
        call dword ptr [esp + 4]
        ret  8
    }
}
typedef void(__fastcall* Fn2)(void*, uint32_t);
} // namespace

uint32_t __fastcall FUN_00402950(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00402A50, self);
    reinterpret_cast<Fn2>(h2::resolveCall(0x00402E90))(self, 0x004029A0u);
    void* const obj = h2::rdp(self, 0x00);
    h2::callThis<uint32_t>(0x00402F30, h2::rdp(obj, 0x0C));
    typedef uint32_t(__stdcall * Api)();
    const uint32_t h = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B188)))();
    const uint32_t edx1 = h2::rd<uint32_t>(self, 0x04);
    const uint32_t r1 = F402950_Call3340(static_cast<uint32_t>(h2::resolveCall(0x00403340)), h, edx1, h, 0x14u);
    void* const obj2 = h2::rdp(self, 0x00);
    const uint32_t ecx2 = h2::rd<uint32_t>(obj2, 0x0C);
    const uint32_t r2 = F402950_Call3060(static_cast<uint32_t>(h2::resolveCall(0x00403060)), ecx2, 8u, r1);
    return F402950_CallTail(static_cast<uint32_t>(h2::resolveCall(0x00402C70)), r2);
}

} // namespace h2::impl
