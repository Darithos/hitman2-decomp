// FUN_005b7340 -- 0x005B7340 -- (iozip.cpp) a virtual stub that ignores its three stack arguments and returns 0: `xor eax,eax ; ret 0xC`.
// Referenced only as slots 16 AND 17 of the vtable 0x0065F4B8 (dwords 0x0065F4F8 / 0x0065F4FC): the vtable start is the address the constructors store
// (`mov dword ptr [esi],0x0065F4B8` at 0x005B72CF / 0x005B73AD), slots (0x0065F4F8 - 0x0065F4B8) / 4 = 16 and 17. No direct call / jump to it in .text (raw E8/E9 scan).
//
//   uint32_t __thiscall FUN_005b7340(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC (callee pops 3 dwords), ECX not read (thiscall by its vtable slots)
//
// EAX = 0 (the whole EAX is written). Not naked: C++ returning 0 with three stack parameters compiles to the same `xor eax,eax ; ret 0Ch`.
// Verified in the function lab (tests/lab/FUN_005b7340.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005b7340(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    return 0u;
}

} // namespace h2::impl
