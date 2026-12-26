// FUN_005ef780 -- 0x005EF780 -- sound-engine object vtable slot 17 (vtables 0x00661420 / 0x00661810: 0x00661464 / 0x00661854; no direct caller): allocate a slot from the handle list
// embedded at this+0x3E and resolve the result through the engine object's lookup.
//
//   uint32_t __thiscall FUN_005ef780(void* this);        // plain RET, no stack argument; EAX = the result of the lookup call (all of EAX)
//
//   h = 0x005F93B0(this + 0x3E);                         // `add ecx,0x3e ; call` : __thiscall, no stack argument, plain RET (allocates a slot in the 0x200-entry list; its EAX is always written)
//   cell = [0x006643D8];                                 // .rdata cell holding 0x006A8C64 (&g_pSysInterface); EAX = cell from here to the call below
//   sys  = [cell];   eng = [sys + 0x98];                 // two loads, unchecked
//   return [0x00664450](eng, h);                         // `push h ; call dword ptr [0x00664450]` : .rdata function pointer = 0x004242C0 (SRefToPtr), __thiscall, ONE stack argument, RET 4;
//                                                        //   the result stays in EAX and is returned
//
// Callee-EAX (R1): the pointer call's result is the function's EAX and its target (SRefToPtr: `jmp [[ecx]+0x100]` on one path) may leave EAX alone: the call goes through a naked preload thunk
// with ECX = eng and EAX = the cell value (0x006A8C64, what the original holds in EAX at the call); the lab mocks the pointer cell with a naked pass-through that sometimes returns its entry EAX.
// The call of 0x005F93B0 writes EAX on every path (`xor eax,eax` or `mov eax,...`), its result is only an argument. The constants 0x006643D8 / 0x00664450 are .rdata (read with g<>).
// Decided from the asm (`add ecx,0x3e`, plain RET, no stack argument read). Globals: g_pSysInterface 0x006A8C64 is read once.
// Verified in the function lab (tests/lab/FUN_005ef780.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push arg ; call fn   (fn = a __thiscall original with one stack argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005ef780_Call1(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005ef780(void* self, void* /*edx*/) {
    const uint32_t h = h2::callThis<uint32_t>(0x005F93B0, static_cast<const uint8_t*>(self) + 0x3E);
    const uint32_t cell = h2::g<uint32_t>(0x006643D8);
    const void* const sys = h2::gp(cell);
    const void* const eng = h2::rdp(sys, 0x98);
    return FUN_005ef780_Call1(P(eng), cell, h2::g<uint32_t>(0x00664450), h);
}

} // namespace h2::impl
