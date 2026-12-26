// FUN_005e6920 -- 0x005E6920 -- scriptvm.cpp: run the 0x005E68B0 walk over two sub-arrays of this, call vf15(arg) on every element object of the pointer array at +0x42, then call 0x005E8970.
//
//   uint32_t __thiscall FUN_005e6920(void* this, uint32_t arg);       // RET 4; ECX = this; EAX = the result of 0x005E8970 (a __thiscall 2-argument callee, RET 8)
//
//   0x005E68B0(this+0x1E, arg);                       // __stdcall-like, two stack arguments, ECX not read
//   0x005E68B0(this+0x2A, arg);                       // (the original has ECX = this here, the callee ignores it)
//   count = [this+0x4A];  for (i = 0; i < count; ++i) { [[this+0x42] + 4*i]->vf15(arg);  count = [this+0x4A]; }     // `call [edx+0x3c]` (slot 15, one argument), receiver unknown
//   return 0x005E8970(ECX = [this+0x84], this, arg);  // EAX at the call = the last loaded count (see below)
//
// Null handler / INT3 inside the size (the pattern `mov edx,[0x006643D4]; mov eax,[edx]; test eax,eax; je int3; call eax` at +0x2C..+0x3C, the INT3 at +0x3C): cov_waiver +0x2C..+0x3C
// (7 instructions, from `mov edx,[0x006643D4]` to the INT3): unreachable. It is the bounds check `cmp edi,eax ; jc body` placed before the loop BODY (the loop's back edge jumps past it): it runs only with
// edi = 0 and eax = count, after `test eax,eax ; jbe end` has already excluded count == 0, so edi < eax always and the jc is always taken. This version does not contain that dead path.
// Callee-EAX: 0x005E8970 is called through a naked preload thunk with EAX = the last loaded count, as in the original (its early exits could leave EAX unchanged); the test mock is a
// pass-through. Verified in the function lab (tests/lab/FUN_005e6920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[esp+8] ; mov edx,fn ; push b ; push a ; call edx    (EAX = the original's EAX at the call: the last loaded count)
__declspec(naked) uint32_t __stdcall F6920_Call8970(void* /*ecx*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uintptr_t /*fn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 20]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_005e6920(void* self, void* /*edx*/, uint32_t arg) {
    h2::callStd<uint32_t>(0x005E68B0, reinterpret_cast<uint32_t>(static_cast<uint8_t*>(self) + 0x1e), arg);
    h2::callStd<uint32_t>(0x005E68B0, reinterpret_cast<uint32_t>(static_cast<uint8_t*>(self) + 0x2a), arg);
    uint32_t count = h2::rd<uint32_t>(self, 0x4a);
    if (count != 0) {
        uint32_t i = 0;
        do {
            const uint32_t arr = h2::rd<uint32_t>(self, 0x42);
            void* const obj = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(arr)), i * 4u);
            h2::vcall<uint32_t>(obj, 15, arg);
            count = h2::rd<uint32_t>(self, 0x4a);
            ++i;
        } while (i < count);
    }
    void* const ecx = h2::rdp(self, 0x84);
    return F6920_Call8970(ecx, count, reinterpret_cast<uint32_t>(self), arg, h2::resolveCall(0x005E8970));
}

} // namespace h2::impl
