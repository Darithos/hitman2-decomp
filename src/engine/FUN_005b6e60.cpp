// FUN_005b6e60 -- 0x005B6E60 -- iozip.cpp (module guess; census r1225, no Ghidra function; referenced by the table at 0x0065F4B8 and the .rdata dword at
// 0x0065F510: a slot of a file-system interface table, no direct caller): opens a file: allocates a 4-byte handle holder (through the allocator object
// [[0x006643CC]] = [0x006A8C58] when one is installed, else the CRT allocator 0x005A0D7B), stores 0x005A1C68(name, mode)'s result (an fopen-like cdecl:
// `push 0x40 ; push mode ; push name ; call 0x005A1C48`) into it and returns the holder, or frees the holder again and returns 0 when the open failed.
//
//   uint32_t __stdcall FUN_005b6e60(const char* name, const char* mode);   // ECX not read (written by `mov ecx,[eax]` first), RET 8
//
//   a = [[0x006643CC]];  p = a ? a->vf1(4) : 0x005A0D7B(4);   *p = f = 0x005A1C68(name, mode);
//   if (f) return p;   b = [[0x006643CC]] (re-read);  if (b) b->vf3(p); else 0x005A0D12(p);   return 0;
//
// 0x006643CC is a .rdata constant (0x006A8C58, read through h2::g, not declared); 0x006A8C58 is the allocator pointer global (read twice).
// Pop counts (frame evidence): slot 1 pops 4 (after it [esp+8] is the first argument with only esi pushed: the pushed 4 is gone; the CRT path pops it
// with `add esp,4`); slot 3 pops 4 (after it pop esi / RET 8 with the pushed p gone). 0x005A0D7B / 0x005A1C68 / 0x005A0D12: plain RET, the caller pops
// (cdecl); 0x005A0D12 is the CRT free (its `push ecx` is a local slot, ECX not read).
// receiver unknown slots 1 / 3: the allocator object behind [0x006A8C58].
// EAX: p (the holder) or 0. Slot 1's result reaches EAX: it is called through a naked preload thunk that enters it with the original's EAX (0x006A8C58,
// the value just loaded from 0x006643CC) and EDX (its vtable). 0x005A0D7B is the CRT malloc (`push [0x6B6768] ; push size ; call 0x5A0D8D ; pop ; pop ;
// ret`): EAX is the inner allocator's result on every path (not traced deeper).
// The original stores through p unchecked (a null allocation faults there): not driven (allocators in the test always return a block).
// Verified in tests/lab/FUN_005b6e60.cpp. Size 99 (0x005B6E60..0x005B6EC2). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// a->vf1(size) entered with ECX = a, EAX = eaxPre, EDX = [a] (like the original's `mov edx,[ecx] ; call [edx+4]`)
__declspec(naked) uint32_t __fastcall FUN_005b6e60_CallAlloc(void* /*a*/, uint32_t /*eaxPre*/, uint32_t /*size*/) {
    __asm {
        mov  eax, edx
        push dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005b6e60(void* /*ecx*/, void* /*edx*/, uint32_t name, uint32_t mode) {
    const uint32_t g1 = h2::g<uint32_t>(0x006643CC);
    void* const a = h2::gp(g1);
    uint8_t* p;
    if (a != nullptr) p = (uint8_t*)(uintptr_t)FUN_005b6e60_CallAlloc(a, g1, 4u);
    else p = (uint8_t*)(uintptr_t)h2::callCdecl<uint32_t>(0x005A0D7B, 4u);
    const uint32_t f = h2::callCdecl<uint32_t>(0x005A1C68, name, mode);
    h2::wr<uint32_t>(p, 0, f);
    if (f != 0) return (uint32_t)(uintptr_t)p;
    void* const b = h2::gp(h2::g<uint32_t>(0x006643CC));
    if (b != nullptr) h2::vcall<uint32_t>(b, 3, (void*)p);
    else h2::callCdecl<uint32_t>(0x005A0D12, (void*)p);
    return 0u;
}

} // namespace h2::impl
