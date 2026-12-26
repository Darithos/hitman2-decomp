// FUN_005efab0 -- 0x005EFAB0 -- sound-engine object vtable slot 47 (vtables 0x00661420 / 0x00661810: 0x006614DC / 0x006618CC; no direct caller): bind the reference `a`: when the engine object
// can resolve it, store it and clear three fields.
//
//   uint32_t __thiscall FUN_005efab0(void* this, uint32_t a);        // RET 4; EAX = 0 on every path (`xor eax,eax` on the store path, the failed `test eax,eax` leaves 0 on the other)
//
//   cell = [0x006643D8];  sys = [cell];  eng = [sys + 0x98];             // .rdata cell holding 0x006A8C64 (&g_pSysInterface); two loads, unchecked
//   r = [0x006643E4](eng, a);                                            // `push edi(=a) ; call dword ptr [0x006643E4]` : .rdata function pointer = 0x00424330 (GeomRefToPtr),
//                                                                        //   __thiscall, one stack argument, RET 4; EAX = cell at the call
//   if (r != 0) { [this+0x48AF] = a;  [this+0x4865] = 0;  [this+0x4861] = 0;  [this+0x485D] = 0; }       // unaligned dwords, in this order
//   return 0;
//
// R1: EAX is 0 at the `ret` on both paths, whatever r was: the function returns `0u` in full. The result r is only tested (all 32 bits), and its callee may leave EAX alone, so the call goes
// through a naked preload thunk with EAX = the cell value, like the original (the lab mocks the pointer cell with a naked pass-through that sometimes returns its entry EAX, a non-zero value:
// a missing preload would take the other branch). Constants 0x006643D8 / 0x006643E4 are .rdata (read with g<>); g_pSysInterface is read once. Same lookup as FUN_005d57f0.
// Decided from the asm (ECX moved to ESI, RET 4); the only references are the two vtable slots.
// Verified in the function lab (tests/lab/FUN_005efab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; push arg ; call fn   (fn = a __thiscall original with one stack argument: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005efab0_Call1(uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*fn*/, uint32_t /*arg*/) {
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

uint32_t __fastcall FUN_005efab0(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t cell = h2::g<uint32_t>(0x006643D8);
    const void* const sys = h2::gp(cell);
    const void* const eng = h2::rdp(sys, 0x98);
    const uint32_t r = FUN_005efab0_Call1(P(eng), cell, h2::g<uint32_t>(0x006643E4), a);
    if (r != 0) {
        h2::wr<uint32_t>(self, 0x48AF, a);
        h2::wr<uint32_t>(self, 0x4865, 0u);
        h2::wr<uint32_t>(self, 0x4861, 0u);
        h2::wr<uint32_t>(self, 0x485D, 0u);
    }
    return 0u;
}

} // namespace h2::impl
