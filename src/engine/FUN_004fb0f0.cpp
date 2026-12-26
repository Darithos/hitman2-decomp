// FUN_004fb0f0 -- 0x004FB0F0 -- Load(stream) method of a level-control class of c2_1.cpp (vtable slot 2 family, like CLevelControl23_Load): run the base load 0x005069F0; when it reports success
// (AL != 0) read six dwords and a byte-sized item from the stream into this+0x261 .. this+0x279 and return 1 in AL, else return the base load's EAX.
//
//   uint32_t __thiscall FUN_004fb0f0(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005069F0(this, stream);            // __thiscall, one stack argument (RET 4); entered with the caller's EAX; may write only AL
//   if ((uint8_t)r == 0) return r;
//   a = 0x0042BDE0(stream, this+0x261);  b = 0x0042BDE0(a, this+0x265);  c = 0x0042BDE0(b, this+0x269);  d = 0x0042BDE0(c, this+0x26D);     // CHAINED: each call's ECX is the previous call's EAX
//   0x0042BDE0(stream, this+0x271);  0x0042BDE0(stream, this+0x275);                                                                         // ECX = the stream again
//   r2 = 0x0042BE20(stream, this+0x279);     // all __thiscall on the stream, ONE stack argument (a destination pointer, RET 4); each ends in `mov eax,esi` (= ECX), a full write
//   return (r2 & 0xFFFFFF00) | 1;
//
// The stack pushes of the four chained calls are made up front (four `lea ; push`) and consumed one per call: each call pops exactly its own dword (RET 4), nothing is left over.
// Callee-EAX: 0x005069F0 through a naked preload thunk (as CLevelControl01_Save). Size 128. Verified in tests/lab/FUN_004fb0f0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall FUN_004fb0f0_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_004fb0f0(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = FUN_004fb0f0_CallThisEax1(h2::resolveCall(0x005069F0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    const uint32_t p = reinterpret_cast<uint32_t>(self);
    const uint32_t a = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x261);
    const uint32_t b = h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(a), p + 0x265);
    const uint32_t c = h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(b), p + 0x269);
    h2::callThis<uint32_t>(0x0042BDE0, reinterpret_cast<void*>(c), p + 0x26D);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x271);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x275);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x279);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
