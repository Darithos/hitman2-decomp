// Differential test: FUN_0040ca70 (0x0040CA70, __thiscall(this, hwnd), RET 4; 217 bytes) against the original.
// this (0x40 bytes) with a MockVT: slot 6 (+0x18; the class's 0x0040D370 pops 3, `ret 0xC`) = MockU32 logging ECX and its 3 arguments.
// [this+0x24] (the poll-exit field) is 0 in 1 case of 32 (the full 200-round Sleep(5) poll), else non-zero (one round).
// IAT slots patched with logging __stdcall mocks (the real APIs never run; restored afterwards): FindWindowA 0x0063B228 (0 in 1 case of 4),
// PeekMessageA 0x0063B25C / GetMessageA 0x0063B268 (each writes all 0x1C bytes of the MSG buffer with scripted dwords, then returns 0 / 1 / random:
// Peek 0 in 1 of 2, Get 0 in 1 of 4), TranslateMessage 0x0063B260 / DispatchMessageA 0x0063B264 (log the 7 MSG dwords they receive: the buffer
// pointer itself is a stack address and differs), Sleep 0x0063B064. Full EAX compared (this / 0).
#include "lab.h"
#include "../../src/engine/FUN_0040ca70.cpp"

namespace {
void t40ca70_Write(void* m) { for (int k = 0; k < 7; ++k) lab::put32(m, k * 4, lab::ret32()); }
void t40ca70_Log(uint32_t id, const void* m) {
    const uint32_t* d = static_cast<const uint32_t*>(m);
    lab::rec(id, nullptr, d[0], d[1], d[2], d[3], d[4], d[5], d[6]);
}
uint32_t t40ca70_Res(uint32_t zeroOneIn) {
    const uint32_t k = lab::ret32();
    if (k % zeroOneIn == 0) return 0u;
    return (k & 0x100u) ? 1u : (lab::ret32() | 1u);
}
uint32_t __stdcall t40ca70_Find(uint32_t a, uint32_t b) { lab::rec(0x0063B228u, nullptr, a, b); return (lab::ret32() % 4u == 0u) ? 0u : (lab::ret32() | 1u); }
uint32_t __stdcall t40ca70_Peek(void* m, uint32_t h, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x0063B25Cu, nullptr, h, a, b, d);
    t40ca70_Write(m);
    return t40ca70_Res(2u);
}
uint32_t __stdcall t40ca70_Get(void* m, uint32_t h, uint32_t a, uint32_t b) {
    lab::rec(0x0063B268u, nullptr, h, a, b);
    t40ca70_Write(m);
    return t40ca70_Res(4u);
}
uint32_t __stdcall t40ca70_Tr(void* m) { t40ca70_Log(0x0063B260u, m); return lab::ret32(); }
uint32_t __stdcall t40ca70_Disp(void* m) { t40ca70_Log(0x0063B264u, m); return lab::ret32(); }
uint32_t __stdcall t40ca70_Sleep(uint32_t ms) { lab::rec(0x0063B064u, nullptr, ms); return lab::ret32(); }
struct t40ca70_Iat {
    uintptr_t slot; uint32_t old;
    t40ca70_Iat(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~t40ca70_Iat() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x0040CA70, 217, FUN_0040ca70) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0040CA70;
    t40ca70_Iat p1(0x0063B228, (void*)&t40ca70_Find);
    t40ca70_Iat p2(0x0063B25C, (void*)&t40ca70_Peek);
    t40ca70_Iat p3(0x0063B260, (void*)&t40ca70_Tr);
    t40ca70_Iat p4(0x0063B264, (void*)&t40ca70_Disp);
    t40ca70_Iat p5(0x0063B268, (void*)&t40ca70_Get);
    t40ca70_Iat p6(0x0063B064, (void*)&t40ca70_Sleep);
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) static uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::put32(self, 0x24, (c.rng.below(32) == 0) ? 0u : (c.rng.u32() | 1u));
        const uint32_t hwnd = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, hwnd); }, [&] { return h2::impl::FUN_0040ca70(self, nullptr, hwnd); });
    }
}
