// FUN_005ecbd0 -- 0x005ECBD0 -- vtable method (slot 39 of the sound classes with vtables 0x00661730 ...): store min(a1, limit) in this+0x805D, where limit = [this.vf41()+0xC4].
//
//   uint32_t __thiscall FUN_005ecbd0(void* this, int32_t a1);    // RET 4; EAX = the stored value = (a1 > limit) ? limit : a1 (all of EAX on both paths)
//
//   obj   = this.vf41();                  // `mov eax,[esi] ; call [eax+0xA4]`: __thiscall, no stack argument (every known slot-41 target ends in a plain RET), ECX = this
//   limit = (int32_t)[obj + 0xC4];
//   if (a1 > limit) { [this+0x805D] = limit; return limit; }        // signed compare (`jle`): a1 <= limit takes the other path
//   [this+0x805D] = a1; return a1;                                  // `mov eax,ecx`
//
// Callee-EAX (R1/stricter wave rule): the result of the virtual call is dereferenced, so the call goes through a naked thunk that enters the callee with EAX = the vtable pointer
// ([this], as the original does), like a callee that returns without writing EAX would leave it; the lab mock is a naked pass-through that sometimes returns its entry EAX. The receiver is
// `this`, so the slot-41 targets of the four known classes (0x005F13C0 / 0x005F1420 / 0x005F2270 / 0x005F3B50) are the relevant ones; a subclass could override the slot.
// Callers: vtable slots only (0x006617CC, 0x00661BF4, 0x00661D74, 0x00661EEC). Convention from the asm (ECX = this, one stack argument, `RET 4`).
// Verified in the function lab (tests/lab/FUN_005ecbd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = [obj] (the vtable pointer, as in the original) ; call [eax+0xA4]
__declspec(naked) uint32_t __stdcall FUN_005ecbd0_Call41(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xA4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005ecbd0(void* self, void* /*edx*/, int32_t a1) {
    const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(FUN_005ecbd0_Call41(self)));
    const int32_t limit = h2::rd<int32_t>(obj, 0xC4);
    if (a1 > limit) {
        h2::wr<int32_t>(self, 0x805D, limit);
        return static_cast<uint32_t>(limit);
    }
    h2::wr<int32_t>(self, 0x805D, a1);
    return static_cast<uint32_t>(a1);
}

} // namespace h2::impl
