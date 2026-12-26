// FUN_005cb160 -- 0x005CB160 -- initialises a ZRunMatPosAnim-style object from a chunk record (zrunmatposanim.cpp): finds the record's 8-byte range (flags in the top two bits of [rec+4]: 0 -> the range is
// inline at rec+8, 0x40/0x80/0xC0 -> it is at rec + [rec+8]), copies its two dwords to this+4 and this+8, then calls 0x005CB1C0 twice with the record and the flags 0x100001 / 0x100002.
//
//   uint32_t __thiscall FUN_005cb160(void* this, void* rec);       // RET 4
//   EAX AT THE RET: the result of the SECOND 0x005CB1C0 call (__thiscall, two stack arguments (rec, flags), RET 8). That callee ends in `xor eax,eax` or in a virtual call's result, so it is not known to write
//   all of EAX: both calls go through a naked preload thunk that enters the callee with the EAX the original had (the range pointer for the first call, the first call's result for the second).
//
// Write order as in the original: this+4, this+8, then the two calls. Convention from the asm (ECX read first, RET 4, one stack argument); no direct caller found (vtable only).
// Verified in the function lab (tests/lab/FUN_005cb160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_005cb160_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall FUN_005cb160_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call FUN_005cb160_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// cdecl(obj, eaxPre, a1, a2): mov ecx,obj ; mov eax,eaxPre ; push a2 ; push a1 ; call 0x005CB1C0 (RET 8) ; ret
__declspec(naked) uint32_t __cdecl FUN_005cb160_Call1C0(void* /*obj*/, uint32_t /*eaxPre*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push 0x005CB1C0
        call FUN_005cb160_ResEdx
        call edx
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005cb160(void* self, void* /*edx*/, void* rec) {
    using h2::rd;
    const uint32_t flags = rd<uint32_t>(rec, 4) & 0xC0000000u;
    uint32_t range;                                                       // eax: pointer to the 8-byte range
    if (flags == 0x40000000u || flags == 0x80000000u || flags == 0xC0000000u)
        range = rd<uint32_t>(rec, 8) + static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec));
    else
        range = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)) + 8u;
    const void* const rangeP = reinterpret_cast<const void*>(static_cast<uintptr_t>(range));
    const uint32_t lo = rd<uint32_t>(rangeP, 0);
    h2::wr<uint32_t>(self, 4, lo);
    const uint32_t hi = rd<uint32_t>(rangeP, 4);
    h2::wr<uint32_t>(self, 8, hi);
    const uint32_t r1 = FUN_005cb160_Call1C0(self, range, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)), 0x100001u);
    return FUN_005cb160_Call1C0(self, r1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rec)), 0x100002u);
}

} // namespace h2::impl
