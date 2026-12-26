// FUN_004174c0 -- 0x004174C0 -- sysinterfaceps2.cpp: a system-interface method that hands its argument to virtual slot 51, drains a pump (slot 53 until it reports no more work and the flag byte at
// this+0x1FAE is clear) when slot 9 says "go", and finally calls 0x0041A620.
//
//   uint32_t __thiscall FUN_004174c0(void* this, uint32_t a);   // RET 4 (ECX = this: `mov esi,ecx`); EAX = the result of 0x0041A620 (plain RET, ECX = this)
//
//   this.vf51(a);                                 // call [vt+0xCC], one stack arg (0x00414C90, RET 4); EAX at the call = the vtable pointer
//   if ((this.vf9(0) & 0xFF) != 0) {              // call [vt+0x24], one stack arg (0x00418E10, RET 4); EAX at the call = vf51's result; only AL is tested
//       do {
//           r = this.vf53(1);                     // call [vt+0xD4], one stack arg (0x00417430, RET 4); vtable re-read every pass, EAX at the call = the vtable pointer
//       } while ((r & 0xFF) != 0 || [this+0x1FAE] != 0);      // `test al,al ; jnz` then `mov al,[esi+0x1FAE] ; test al,al ; jnz`
//   }
//   return 0x0041A620(this);                      // EAX at the call = vf9's result when slot 9 said "stop", else (r & 0xFFFFFF00) (AL was reloaded with the zero flag byte)
//
// Slots are those of the vtable 0x0063BEC0 (stored by 0x004166AF in 0x00416540, the system-interface constructor): slot 9 -> 0x00418E10, 51 -> 0x00414C90, 53 -> 0x00417430, all RET 4 (read from
// the exe). Callee-EAX (R1): every virtual call and 0x0041A620 can leave EAX bits 8..31 untouched and the EAX at the final call is a mix of earlier results, so each call goes through a naked
// preload thunk that loads ECX / EAX like the original; 0x0041A620 (`mov ecx,[0x006A8C64] ; call 0x0041A170 ; mov ecx,[0x006A8C64] ; jmp 0x0041A0E0`) is resolved through h2::resolveCall + ResEdx.
// pad 004174df(1 byte NOP, skipped): alignment filler before the loop head, executed once by the original, no effect.
// Verified in the function lab (tests/lab/FUN_004174c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F74c0_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved.
__declspec(naked) void __stdcall F74c0_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F74c0_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,[esi] ; push a ; mov ecx,esi ; call [eax+0xCC]   (EAX = the vtable pointer)
__declspec(naked) uint32_t __stdcall F74c0_V51(void* /*self*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xCC]
        ret  8
    }
}
// mov edx,[esi] ; push 0 ; mov ecx,esi ; call [edx+0x24]   (EAX = eaxIn = vf51's result)
__declspec(naked) uint32_t __stdcall F74c0_V9(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        call dword ptr [edx + 0x24]
        ret  8
    }
}
// mov eax,[esi] ; push 1 ; mov ecx,esi ; call [eax+0xD4]   (EAX = the vtable pointer)
__declspec(naked) uint32_t __stdcall F74c0_V53(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 1
        call dword ptr [eax + 0xD4]
        ret  4
    }
}
// mov ecx,esi ; call 0x0041A620   (EAX = eaxIn)
__declspec(naked) uint32_t __stdcall F74c0_A620(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0x0041A620
        call F74c0_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004174c0(void* self, void* /*edx*/, uint32_t a) {
    uint32_t eax = F74c0_V51(self, a);
    eax = F74c0_V9(self, eax);
    if ((eax & 0xFFu) != 0) {
        for (;;) {
            eax = F74c0_V53(self);
            if ((eax & 0xFFu) != 0) continue;
            const uint8_t flag = h2::rd<uint8_t>(self, 0x1FAE);
            eax = (eax & 0xFFFFFF00u) | flag;                 // mov al,[esi+0x1FAE]
            if (flag != 0) continue;
            break;
        }
    }
    return F74c0_A620(self, eax);
}

} // namespace h2::impl
