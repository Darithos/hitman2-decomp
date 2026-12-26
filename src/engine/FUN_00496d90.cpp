// FUN_00496d90 -- 0x00496D90 -- cut-sequence character-sound event: resolve an object either through virtual slot 37 of this (when the dword at this+0x7A is set) or from the ZString-like
// text at this+0x7F (non-empty: virtual slot 36 with the text pointer), then run 0x005BC210 on the result with the byte at this+0x7E.
//
//   uint32_t __thiscall FUN_00496d90(void* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = 0, or the full result of 0x005BC210
//
//   if ([this+0x7A] != 0) o = this.vf37(a1, [this+0x7A]);                       // call [edx+0x94] (0x94/4 = 37), 2 stack args; EAX at the call = a1
//   else { s = this+0x7F;
//          if (0x005B2B40(s) == 0) return 0;                                   // strlen of the text [s]: __thiscall, plain RET, full EAX
//          vt = [this];  p = 0x005B3060(s);                                    // returns the text pointer [s] (`mov eax,[ecx] ; ret`)
//          o = (call [vt+0x90] (slot 36), this, a1, a2, p) }                    // 3 stack args; EAX at the call = p; the vtable pointer is read BEFORE the 0x005B3060 call
//   if (o == 0) return 0;
//   return 0x005BC210(o, (uint8_t)[this+0x7E]);                                 // __thiscall (ECX = o), RET 4; EAX at the call = o
//
// Callee-EAX: all three virtual / big callees can be any class or end in a chain of calls, so each result that reaches EAX (the vf36 / vf37 result is tested and used as `this`, the
// 0x005BC210 result is returned) goes through a naked preload thunk with the original's EAX; the lab mocks are naked pass-throughs. Slot numbers are relative to the vtable of the receiver
// (no constructor of this class found for this unnamed function; the stored vtable was not available).
// Verified in the function lab (tests/lab/FUN_00496d90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,a1 ; mov edx,[ecx] ; push z ; push a1 ; call [edx+0x94]
__declspec(naked) uint32_t __stdcall FUN96D90_Call37(void* /*self*/, uint32_t /*a1*/, uint32_t /*z*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        push eax
        call dword ptr [edx + 0x94]
        ret  12
    }
}
// mov ecx,this ; mov eax,p ; mov edx,vt ; push p ; push a2 ; push a1 ; call [edx+0x90]
__declspec(naked) uint32_t __stdcall FUN96D90_Call36(void* /*self*/, uint32_t /*vt*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*p*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 20]
        push eax
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x90]
        ret  20
    }
}
// mov ecx,o ; mov eax,o ; push b ; call 0x005BC210 (the target address, resolved by the caller through h2::resolveCall, comes as the 4th argument)
__declspec(naked) uint32_t __stdcall FUN96D90_Call5BC210(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/, uintptr_t /*target*/) {
    __asm {
        mov  edx, dword ptr [esp + 16]
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        push dword ptr [esp + 8]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00496d90(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t o;
    const uint32_t z = h2::rd<uint32_t>(self, 0x7A);
    if (z != 0u) {
        o = FUN96D90_Call37(self, a1, z);
    } else {
        void* const s = static_cast<uint8_t*>(self) + 0x7F;
        if (h2::callThis<uint32_t>(0x005B2B40, s) == 0u) return 0u;
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t p = h2::callThis<uint32_t>(0x005B3060, s);
        o = FUN96D90_Call36(self, vt, a1, a2, p);
    }
    if (o == 0u) return 0u;
    const uint32_t b = h2::rd<uint8_t>(self, 0x7E);
    return FUN96D90_Call5BC210(reinterpret_cast<void*>(static_cast<uintptr_t>(o)), b, o, h2::resolveCall(0x005BC210));
}

} // namespace h2::impl
