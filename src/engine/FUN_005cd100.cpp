// FUN_005cd100 -- 0x005CD100 (114 bytes) -- zrunmatposanim.cpp (module guess of the prep): a 16-byte-aligned REALLOC callback (its address is pushed as an
// immediate at 0x005B3352, next to the other allocator callbacks handed to a subsystem; no direct caller): allocates n + 0x10 bytes through the game's memory
// manager (g_pMemoryManager 0x006A8C58, reached through the .rdata dword 0x006643CC; when it is null through the CRT malloc 0x005A0D7B), aligns the block
// to 16 bytes and stores the raw pointer in the dword before it, copies the old block's size (masked to 29 bits, from the dword at p-8) with memcpy
// 0x005A1EF0, frees the old raw pointer (the dword at p-4) through the manager's slot 3 or the CRT free 0x005A0D12, and returns the aligned block.
//
//   uint32_t __cdecl FUN_005cd100(void* p, uint32_t n);          // plain RET, the caller pops; EAX = the aligned block
//
// Convention from the bytes: ECX is loaded before any read ([0x006643CC]); two stack arguments read at [esp+4] / [esp+8] (the second before the pushes, the
// first at [esp+0xC] after two pushes); plain RET; the one reference passes it as a function pointer (no caller's `add esp` to see): __cdecl.
// Callees: slot 1 (+4) of the manager (allocate: one stack argument, `jmp 0x005CD129` then `push esi` without any `add esp`: the frame from there on is
// right only if it popped its argument), slot 3 (+0xC) (free: one argument, `pop edi ; ... pop esi ; ret` right after it restore the saved registers only if
// it popped it; 0x004029D0 calls the same slot the same way); 0x005A0D7B malloc, 0x005A1EF0 memcpy (dst, src, n), 0x005A0D12 free: CRT __cdecl, the caller
// does `add esp,4` / `add esp,0xC` / `add esp,4`. The `push edi` at 0x005CD158 before the je is the argument of either free call.
// Callee-EAX rule: the manager's allocate result becomes EAX's source; it is called through a naked preload thunk with EAX = n + 0x10 (the original's EAX
// at that call) and EDX = the manager's vtable (as the original has it).
// Globals: 0x006A8C58 read twice (pointer, null-checked each time); 0x006643CC is an .rdata constant (= 0x006A8C58), read as such. No SEH frame, no x87.
// Verified in the function lab (tests/lab/FUN_005cd100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {
namespace {
// __fastcall(mm, sz): EAX = sz (the original's EAX at the call), EDX = [mm], ECX = mm, push sz, call slot 1 (+4); it pops its argument.
__declspec(naked) uint32_t __fastcall F5CD100_Alloc(void* /*mm*/, uint32_t /*sz*/) {
    __asm {
        mov  eax, edx
        push edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 4]
        ret
    }
}
} // namespace

uint32_t __cdecl FUN_005cd100(void* p, uint32_t n) {
    void* mm = h2::gp(h2::g<uint32_t>(0x006643CC));
    const uint32_t sz = n + 0x10u;
    uint32_t blk;
    if (mm != nullptr) blk = F5CD100_Alloc(mm, sz);
    else blk = h2::callCdecl<uint32_t>(0x005A0D7B, sz & 0x1FFFFFFFu);
    uint8_t* q = reinterpret_cast<uint8_t*>((blk + 0x10u) & 0xFFFFFFF0u);
    h2::wr<uint32_t>(q - 4, 0, blk);
    uint8_t* const old = static_cast<uint8_t*>(p);
    h2::callCdecl<uint32_t>(0x005A1EF0, static_cast<void*>(q), p, h2::rd<uint32_t>(old - 8, 0) & 0x1FFFFFFFu);
    void* mm2 = h2::gp(h2::g<uint32_t>(0x006643CC));
    const uint32_t raw = h2::rd<uint32_t>(old - 4, 0);
    if (mm2 != nullptr) h2::vcall<void>(mm2, 3, raw);
    else h2::callCdecl<void>(0x005A0D12, raw);
    return reinterpret_cast<uint32_t>(q);
}

} // namespace h2::impl
