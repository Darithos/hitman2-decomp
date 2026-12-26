// Differential test: FUN_0040d370 (0x0040D370, RET 0xC, __thiscall) against the original. The two IAT slots 0x0063B24C (SendMessageA) and 0x0063B248 (PostMessageA) are patched with logging __stdcall
// mocks (4 arguments, random full EAX) for the test and restored: the real APIs never run and no real message is sent. LIMIT: nothing checks what the real APIs do; the test checks the slot used, the
// four arguments (hwnd constant 0 on the send path, 0xFFFF / [this+0x24] on the post path, msg = [this+4], wparam = ([this+8] << 8) + a1, lparam = a2) and that the API result is the full EAX.
// a3 has random upper bytes: only its low byte counts.
#include "lab.h"
#include "../../src/engine/FUN_0040d370.cpp"

namespace {
uint32_t __stdcall F40D370_MockSend(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x0063B24Cu, nullptr, a, b, c, d); return lab::ret32(); }
uint32_t __stdcall F40D370_MockPost(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { lab::rec(0x0063B248u, nullptr, a, b, c, d); return lab::ret32(); }
struct F40D370_IatPatch {
    uintptr_t slot; uint32_t old;
    F40D370_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~F40D370_IatPatch() { memcpy((void*)slot, &old, 4); }
};
}

LAB_TEST(0x0040D370, 91, FUN_0040d370) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040D370;
    F40D370_IatPatch pSend(0x0063B24C, (void*)&F40D370_MockSend);
    F40D370_IatPatch pPost(0x0063B248, (void*)&F40D370_MockPost);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x24, 0u);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        uint32_t a3 = c.rng.u32();
        if (c.rng.coin()) a3 &= 0xFFFFFF00u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_0040d370(self, nullptr, a1, a2, a3); });
    }
}
