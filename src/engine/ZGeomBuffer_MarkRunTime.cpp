// ZGeomBuffer_MarkRunTime -- 0x00427EF0 -- mark the buffer as run-time: remember the count, set the flag and allocate the run-time block.
//
//   uint32_t __thiscall ZGeomBuffer_MarkRunTime(void* this);      // plain RET, no stack argument; EAX = the result of the allocation call (see below)
//
//   n = [this+0x20];                                        // MSVC divides by a constant: hi = (n * 0x24924925) >> 32 ; q = (((n - hi) >> 1) + hi) >> 6   (= n / 112 for unsigned n: the usual divide-by-7 idiom with a shift of 6 instead of 2)
//   base = [this+0x61];                                     // unaligned dword read (the struct is packed)
//   [this+0x28] = n;  size = (base - q) << 2;  [this+0x24] = 1;
//   p = 0x004DFA10(size);                                   // __cdecl, one stack argument (`push eax ; call ; add esp,4`)
//   [this+0x5D] = p;                                        // unaligned dword write
//   return p;                                               // EAX stays the result of the call
//
// EAX AT THE RET (callee-EAX): 0x004DFA10 is the allocator front end (`mov ecx,[0x6A8C58] ; test ; jz ... jmp 0x005A0D7B ; else call [vtable+4] ; ret`): its callees can return without writing EAX
// (the original's EAX at the call is `size`), so the call goes through a naked thunk that preloads EAX = size (CallCdecl1Eax pattern); the lab mock sometimes returns its entry EAX unchanged.
// The result is also stored to +0x5D, so a wrong EAX would also corrupt the object.
// Only caller 0x0041FCF8 (MarkRunTime wrapper): `call`, ECX = this.
// Verified in the function lab (tests/lab/ZGeomBuffer_MarkRunTime.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov eax, eaxIn ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZGeomBuffer_MarkRunTime_CallCdecl1Eax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZGeomBuffer_MarkRunTime(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 0x20);
    const uint32_t hi = static_cast<uint32_t>((static_cast<uint64_t>(n) * 0x24924925ull) >> 32);
    const uint32_t base = h2::rd<uint32_t>(self, 0x61);
    h2::wr<uint32_t>(self, 0x28, n);
    const uint32_t q = (((n - hi) >> 1) + hi) >> 6;
    const uint32_t size = (base - q) << 2;
    h2::wr<uint32_t>(self, 0x24, 1u);
    const uint32_t p = ZGeomBuffer_MarkRunTime_CallCdecl1Eax(h2::resolveCall(0x004DFA10), size, size);
    h2::wr<uint32_t>(self, 0x5D, p);
    return p;
}

} // namespace h2::impl
