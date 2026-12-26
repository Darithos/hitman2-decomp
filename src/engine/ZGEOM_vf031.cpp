// ZGEOM vtable slot 31 -- 0x0043D150 -- thunk: forwards to the geometry's inner object, TAIL CALL `jmp 0x005BC840` with ECX = this->0x8.
//
//   uint32_t __thiscall ZGEOM_vf031(ZGEOM* this, void* a);          // RET 4 (the callee's); EAX: see below
//
//   mov ecx,[ecx+8] ; jmp 0x005BC840          // the one stack argument is passed through untouched
//
// EAX AT THE RET: the thunk never writes EAX, and the callee can return without writing it (FUN_005bc840 returns straight away (`jz 0x005bc962`) when [this+0x50] is 0 without ever writing EAX), so the function hands back the
// CALLER's EAX on that path. The second parameter is therefore `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX for exactly such functions) and the callee
// is entered through a small naked thunk that loads ECX and EAX like the original had them. Verified in the function lab (tests/lab/ZGEOM_vf031.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZGEOM_vf031_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf031(void* self, uint32_t entryEax, void* a) {
    const uint32_t inner = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(self, 8)));
    return ZGEOM_vf031_CallEax1(h2::resolveCall(0x005BC840), inner, entryEax, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a)));
}

} // namespace h2::impl
