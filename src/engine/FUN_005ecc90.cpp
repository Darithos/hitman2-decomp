// FUN_005ecc90 -- 0x005ECC90 -- vtable method (slot 24 of the sound classes with vtables 0x00661730 ...): same as FUN_005ecc50 but the record is kept in this+0xA269: allocate a record
// from a1, remember it and hand it to the system object's slot 23 together with a1 and a2.
//
//   uint32_t __thiscall FUN_005ecc90(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of the slot-23 call (all of EAX, see below)
//
//   r = 0x005D4FD0(a1);                         // __cdecl, one stack argument (`push edi ; call ; add esp,4`), plain RET; its EAX = r, stored first
//   [this+0xA269] = r;
//   obj = [[0x00664420]];                       // 0x00664420 is a .rdata cell holding 0x006A8C60 (a global holding the object pointer, vtable 0x0063BA40); read unchecked
//   return obj.vf23(a2, r, a1, 0, 0);           // `mov edx,[ecx] ; ... call [edx+0x5C]`, __thiscall, FIVE stack arguments pushed 0,0,a1,r,a2 (a2 pushed last = first C argument),
//                                               // callee pops them (0x0040F3C0: RET 0x14); ECX = obj, EAX at the call = a2 (`mov eax,[esp+0x20]` right before the push)
//
// Callee-EAX (R1/stricter wave rule): the original's EAX at its RET is the result of the virtual call, and EAX at the call is a2. The receiver is a loaded pointer (any class could
// override the slot), so the call goes through a naked thunk that enters the callee with ECX = obj, EDX = vtable and EAX = a2 exactly like the original; the lab mock is a naked
// pass-through that sometimes returns its entry EAX (the known target 0x0040F3C0 writes EAX on every path).
// Callers: vtable slots only (0x00661790, 0x00661BB8, 0x00661D38, 0x00661EB0). Convention from the asm (ECX = this read after `mov esi,ecx`, two stack arguments, `RET 8`).
// Globals: 0x00664420 (.rdata constant) is read with g<>; the cell it names, 0x006A8C60, holds the object pointer and is read once through h2::gp (pointer fixture in the lab test).
// Verified in the function lab (tests/lab/FUN_005ecc90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = obj ; edx = [obj] ; eax = a2 ; push 0, 0, a1, r, a2 ; call [edx+0x5C]   (the callee pops the five arguments)
__declspec(naked) uint32_t __stdcall FUN_005ecc90_Call23(void* /*obj*/, uint32_t /*a2*/, uint32_t /*r*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push 0
        push 0
        push dword ptr [esp + 24]         // a1 (was at +16 before the two pushes of 0)
        push dword ptr [esp + 24]         // r  (was at +12; the push of a1 moved it to +24 again)
        push eax                          // a2
        call dword ptr [edx + 0x5C]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_005ecc90(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r = h2::callCdecl<uint32_t>(0x005D4FD0, a1);
    h2::wr<uint32_t>(self, 0xA269, r);
    void* const obj = h2::gp(h2::g<uint32_t>(0x00664420));
    return FUN_005ecc90_Call23(obj, a2, r, a1);
}

} // namespace h2::impl
