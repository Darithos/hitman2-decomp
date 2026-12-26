// CClothBundle_LoadInit -- 0x004CBAF0 -- clothbundle.cpp: load-from-script-record method: read two values out of the record `src` with the record reader 0x005C1430 (the first into this+0x74, the
// second turned into a flag byte at this+0x80), then fetch a 16-bit id from the engine object ([g_pSysInterface+0x98]) with 0x004206E0 and store it at this+0x72.
//
//   uint32_t __thiscall CClothBundle_LoadInit(void* this, void* src);          // RET 4; EAX = the EAX that 0x004206E0 leaves (full; see below)
//
//   [this+0x74] = 0x005C1430(src);                       // __thiscall, plain RET (ECX = src), advances the read cursor in src; EAX = the value on every path (`mov eax,edx` before each ret)
//   r2 = 0x005C1430(src);   [this+0x80] = (r2 != 0);     // `test eax,eax ; setnz al`: a byte store
//   r = 0x004206E0(engine = [[0x006A8C64]+0x98], 0x0068B398, 0, 0x0068B328, 0x85);     // __thiscall, RET 0x10 (four stack arguments, pushed 0x85, 0x0068B328, 0, 0x0068B398 in that order)
//   [this+0x72] = (uint16_t)r;  return r;
//
// EAX AT THE RET: the result of 0x004206E0 in full. Callee-EAX: that function (1079 bytes, SEH, writes EAX on most paths) is entered with EAX = (r2 & 0xFFFFFF00) | (r2 != 0) (the `setnz al` leaves
// bits 8..31 of the second reader result in EAX), so the call goes through a naked preload thunk (LI_Call) and the lab mock is a naked pass-through that sometimes returns its entry EAX.
// 0x0068B398 / 0x0068B328 are addresses of .data strings (address-of, not accesses): pushed as immediates in the thunk.
// Size 79. Verified in the function lab (tests/lab/CClothBundle_LoadInit.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,engine ; mov eax,eaxv ; push 0x85 ; push 0x0068B328 ; push 0 ; push 0x0068B398 ; call fn      (RET 0x10 callee pops the four stack arguments)
__declspec(naked) uint32_t __stdcall LI_Call(uintptr_t /*fn*/, void* /*engine*/, uint32_t /*eaxv*/) {
    __asm {
        mov  ecx, dword ptr [esp + 8]
        mov  eax, dword ptr [esp + 12]
        push 0x85
        push 0x0068B328
        push 0
        push 0x0068B398
        call dword ptr [esp + 20]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CClothBundle_LoadInit(void* self, void* /*edx*/, void* src) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x005C1430, src);
    h2::wr<uint32_t>(self, 0x74, r1);
    const uint32_t r2 = h2::callThis<uint32_t>(0x005C1430, src);
    const uint32_t flag = (r2 != 0) ? 1u : 0u;
    h2::wr<uint8_t>(self, 0x80, static_cast<uint8_t>(flag));
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t r = LI_Call(h2::resolveCall(0x004206E0), engine, (r2 & 0xFFFFFF00u) | flag);
    h2::wr<uint16_t>(self, 0x72, static_cast<uint16_t>(r));
    return r;
}

} // namespace h2::impl
