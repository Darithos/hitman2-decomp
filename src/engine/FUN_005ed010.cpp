// FUN_005ed010 -- 0x005ED010 -- vtable method (slot 19 of the sound classes with vtables 0x00661730 ...; no direct caller): create the OS event, store its handle in the global 0x006CD068, run
// the base method 0x005F99F0 and, when that succeeded, call this.vf35.
//
//   uint32_t __thiscall FUN_005ed010(void* this);      // plain RET, no stack argument; EAX: see below
//
//   h = call [0x0063B078](0, 0, 0, 0);                 // IAT slot of KERNEL32!CreateEventA, __stdcall with FOUR stack arguments (pops them); the slot is read at the call
//   [0x006CD068] = h;                                  // 0x006CD068 is written BEFORE 0x005F99F0 runs
//   r1 = 0x005F99F0(this);                             // __thiscall, no stack argument, plain RET; EAX at the call = h (still in EAX after the store)
//   if ((uint8_t)r1 == 0) return r1;                   // `test al,al ; jnz` not taken: EAX = the callee's EAX, in full
//   r2 = this.vf35();                                  // `mov eax,[esi] ; mov ecx,esi ; call [eax+0x8C]`: __thiscall, no stack argument, EAX at the call = the vtable pointer
//   return (r2 & 0xFFFFFF00) | ((uint8_t)r2 != 0);     // `test al,al ; setnz al` writes only AL
//
// Callee-EAX (R1/stricter wave rule): both callees can return without writing all of EAX (0x005F99F0 ends in `mov al,1` or a bare `ret`; slot 35 targets 0x005FAA80 `mov al,1`, 0x005F1540
// `setnz al`), so each call goes through a naked thunk that enters the callee with the original's EAX (h resp. the vtable pointer); the lab mocks are naked pass-throughs. 0x005F99F0 is
// resolved with h2::resolveCall in the thunk (ResEdx keeps EAX/ECX).
// Globals: 0x006CD068 (.data, written, the event handle). The lab maps the exe with unresolved imports: the test patches the IAT dword 0x0063B078 with a logging __stdcall mock.
// Callers: vtable slots only (0x0066177C ...). Convention from the asm (ECX = this, plain RET, nothing pushed after the four zero arguments of the API).
// Verified in the function lab (tests/lab/FUN_005ed010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005ed010_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005ed010_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005ed010_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// ecx = obj ; eax = eaxIn (the API's result, as in the original) ; call 0x005F99F0
__declspec(naked) uint32_t __stdcall FUN_005ed010_Call99F0(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 005F99F0h
        call FUN_005ed010_ResEdx
        call edx
        ret  8
    }
}
// ecx = obj ; eax = [obj] (the vtable pointer, as in the original) ; call [eax+0x8C]
__declspec(naked) uint32_t __stdcall FUN_005ed010_Call35(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x8C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005ed010(void* self, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t h = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B078)))(0u, 0u, 0u, 0u);
    h2::gset<uint32_t>(0x006CD068, h);
    const uint32_t r1 = FUN_005ed010_Call99F0(self, h);
    if ((r1 & 0xFFu) == 0u) return r1;
    const uint32_t r2 = FUN_005ed010_Call35(self);
    return (r2 & 0xFFFFFF00u) | ((r2 & 0xFFu) != 0u ? 1u : 0u);
}

} // namespace h2::impl
