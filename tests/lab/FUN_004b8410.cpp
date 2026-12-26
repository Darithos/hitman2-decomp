// Differential test: FUN_004b8410 (0x004B8410) against the original code. r1 = 0x004B83F0(this, a2) (__thiscall, RET 4: mocked at its call site 0x004B8418, returns a full random EAX,
// as the real callee does); tgt = [this+0x6E]; return tgt.vf16(1). Slot 16 is a NAKED EAX pass-through mock (RET 4, the arity of 0x0043BA90) that logs its ECX, its argument and its entry
// EAX (= r1) and returns it unchanged / with only AL replaced / random; full EAX compared. [this+0x6E] is read after the first call (the mock rewrites it in some cases to point at a
// second target object, so a read before the call would show). The unused first argument is random.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004b8410.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_tgt[2] = {nullptr, nullptr};
uint32_t __fastcall M4B83F0(void* self, void*, uint32_t a) {
    lab::rec(0x004B83F0, self, a);
    const uint32_t r = lab::ret32();
    if (r & 4) lab::putp(g_self, 0x6E, g_tgt[(r >> 4) & 1]);              // the callee changes the target pointer
    return lab::ret32();
}
uint32_t __cdecl H16(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(16, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M16() {                   // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H16
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B8410, 27, FUN_004b8410) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B8410;
    lab::CallMocks cm;
    cm.mock(0x004B83F0, (void*)&M4B83F0);
    cm.sites({0x004B8418});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(16, (void*)&M16);
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t tgt0[0x20];
    alignas(16) uint8_t tgt1[0x20];
    g_self = self;
    g_tgt[0] = tgt0;
    g_tgt[1] = tgt1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tgt0, sizeof tgt0);
    sc.add(tgt1, sizeof tgt1);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tgt0, sizeof tgt0);
        lab::fill(c.rng, tgt1, sizeof tgt1);
        lab::putp(tgt0, 0, vt.slot);
        lab::putp(tgt1, 0, vt.slot);
        lab::putp(self, 0x6E, tgt0);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004b8410(self, nullptr, a1, a2); });
    }
}
