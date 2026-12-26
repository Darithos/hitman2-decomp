// Differential test: FUN_005d5c80 (0x005D5C80, __thiscall(String* str), RET 4) against the original code. The function pointer at 0x00664438 (.bss) is patched (lab copy of the
// image, restored afterwards) with a __thiscall mock (1 stack argument, popped) that logs ECX (= [this+0x15], an unaligned field set to a random dword) and fills the WHOLE 10000-byte
// buffer (R2: the original's frame room; one case in 128, the others the first 64 bytes) with junk, then writes a NUL-terminated string of the length chosen for the case (0..40, random non-zero bytes) at its start.
// str = {+0 begin, +4 end, +8 capacity end} over a 0x80-byte buffer block; sizes and capacities drive every branch: len <= size (with and without the NUL move), len > size with
// the copy ending at the string end, in-place append, and growth (with an old buffer and with begin = end = 0, which skips the free). Mocks: 0x005A1EF0 (memmove, __cdecl, 3 args;
// a pointer into the stack buffer is logged as its OFFSET in the buffer, since the two sides' frames differ), 0x005D6320 (alloc, RET 4, logs ECX and the size, returns the new
// block), 0x005D67F0 (copy, ECX / EDX inputs + 1 arg, RET 4, returns new block + 0..31), 0x005D6340 (free, RET 8). EAX compared in full; this, str, the buffer and the new block
// are compared. LIMIT: the real memmove / allocator / copy and the real buffer filler are not run; 0x005A1750 (_chkstk) runs for real on the original's side only.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5c80.cpp"

namespace {
uint8_t* k5d5c80_nb;
uintptr_t k5d5c80_buf = 0;
uint32_t k5d5c80_len = 0;
bool k5d5c80_full = false;
uint32_t k5d5c80_norm(uint32_t v) {
    if (k5d5c80_buf && v >= k5d5c80_buf && v <= k5d5c80_buf + 10000) return 0xB0000000u + (uint32_t)(v - k5d5c80_buf);
    return v;
}
uint32_t __fastcall k5d5c80_Fill(uint32_t ecx, uint32_t, char* buf) {
    k5d5c80_buf = (uintptr_t)buf;
    lab::rec(0x00664438, nullptr, ecx);
    memset(buf, 0x5A, k5d5c80_full ? 10000 : 64);
    for (uint32_t k = 0; k < k5d5c80_len; ++k) { const uint8_t b = (uint8_t)lab::ret32(); buf[k] = (char)(b ? b : 0x41); }
    buf[k5d5c80_len] = 0;
    return lab::ret32();
}
void __cdecl k5d5c80_Move(uint32_t a, uint32_t b, uint32_t n) { lab::rec(0x005A1EF0, nullptr, k5d5c80_norm(a), k5d5c80_norm(b), n); }
uint32_t __fastcall k5d5c80_Alloc(uint32_t ecx, uint32_t, uint32_t n) { lab::rec(0x005D6320, nullptr, ecx, n); return (uint32_t)(uintptr_t)k5d5c80_nb; }
uint32_t __fastcall k5d5c80_Copy(uint32_t ecx, uint32_t edx, uint32_t a) { lab::rec(0x005D67F0, nullptr, ecx, edx, a); return (uint32_t)(uintptr_t)k5d5c80_nb + lab::ret32() % 32u; }
void __fastcall k5d5c80_Free(uint32_t ecx, uint32_t, uint32_t a, uint32_t b) { lab::rec(0x005D6340, nullptr, ecx, a, b); }
struct k5d5c80_Patch {
    k5d5c80_Patch(uintptr_t s, void* fn) : slot(s) {
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        memcpy((void*)slot, &fn, 4);
    }
    ~k5d5c80_Patch() { memcpy((void*)slot, &old, 4); DWORD p2; VirtualProtect((void*)slot, 4, prot, &p2); }
    uintptr_t slot; uint32_t old = 0; DWORD prot = 0;
};
}

LAB_TEST(0x005D5C80, 383, FUN_005d5c80) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005D5C80;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&k5d5c80_Move);
    cm.mock(0x005D6320, (void*)&k5d5c80_Alloc);
    cm.mock(0x005D67F0, (void*)&k5d5c80_Copy);
    cm.mock(0x005D6340, (void*)&k5d5c80_Free);
    cm.sites({0x005D5CF3, 0x005D5D69, 0x005D5D78, 0x005D5D86, 0x005D5DA4, 0x005D5DD4});
    if (!cm.ok()) c.fail("call mocks not set up");
    k5d5c80_Patch patch(0x00664438, (void*)&k5d5c80_Fill);
    alignas(16) static uint8_t self[0x20], str[0x10], buf[0x80], nb[0x100];
    k5d5c80_nb = nb;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(str, sizeof str); sc.add(buf, sizeof buf); sc.add(nb, sizeof nb);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, str, sizeof str); lab::fill(c.rng, buf, sizeof buf); lab::fill(c.rng, nb, sizeof nb);
        const uint32_t len = c.rng.below(41);
        k5d5c80_len = len;
        k5d5c80_full = (i % 128) == 0;                                     // the whole 10000-byte region is written now and then (R2), not always: the traced run steps every rep iteration
        const uint32_t sel = c.rng.below(6);
        if (sel == 0 && len > 0) {                                        // empty, unallocated string: growth without a free
            lab::put32(str, 0, 0); lab::put32(str, 4, 0); lab::put32(str, 8, 1 + c.rng.below(len));
        } else {
            const uint32_t off = c.rng.below(8);
            uint32_t size = c.rng.below(24);
            if (sel == 1) size = len;                                     // len == size
            if (sel == 2 && len > 0) size = len - 1 - c.rng.below(len < 4 ? len : 4);
            const uint32_t extra = c.rng.below(0x80 - off - size);
            const uint32_t b = (uint32_t)(uintptr_t)buf + off;
            lab::put32(str, 0, b); lab::put32(str, 4, b + size); lab::put32(str, 8, b + size + extra);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { k5d5c80_buf = 0; return original(self, nullptr, str); }, [&] { k5d5c80_buf = 0; return h2::impl::FUN_005d5c80(self, nullptr, str); });
    }
}
