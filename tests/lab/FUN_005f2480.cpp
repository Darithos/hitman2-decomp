// Differential test: FUN_005f2480 (0x005F2480; ECX handed on, no stack argument, plain RET) against the original.
// Globals: 0x0069D3EC..0x0069D3FB (the two 7-byte names, random), 0x006CD1B0..0x006CD26F (the OpenAL function pointers, set to the mocks below each case;
// 0x006CD25C / 260 / 264 / 268 are outputs).
// Direct callees mocked: 0x005F1D00 and 0x005F2280 (they read no ECX; fastcall mocks log ECX anyway, AL scripted 0 / 1 with random upper bits),
// 0x005A1945 (cdecl, 1 argument: the message address).
// Function-pointer targets: NAKED cdecl mocks (the caller pops) that log their tag, their entry EAX and every argument dword (the name buffers of
// alGetProcAddress by their 7 bytes, never by address), and return either their entry EAX (a target that does not write EAX) or a scripted value.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f2480.cpp"

namespace {
alignas(16) uint8_t g_self_5f2480[0x20];

uint32_t __cdecl H_5f2480(uint32_t tag, uint32_t eaxIn, uint32_t n, uint32_t a, uint32_t b) {
    if (tag == 0x1B0u) {
        lab::rec(tag, nullptr, n);      // the entry EAX is the caller's buffer address on the first call (not comparable): not logged
        for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(a))[i]);
        return lab::ret32();
    }
    lab::rec(tag, nullptr, eaxIn, n, n > 0 ? a : 0u, n > 1 ? b : 0u);
    const uint32_t r = lab::ret32();
    switch (tag) {
        case 0x24Cu: return (r % 4) == 0 ? 0u : ((r % 4) == 1 ? eaxIn : (lab::ret32() | 1u));
        case 0x1D8u: return (r % 4) < 2 ? 0u : ((r % 4) == 2 ? eaxIn : lab::ret32());
        default: return (r & 1) ? eaxIn : lab::ret32();
    }
}
// naked cdecl mocks: [esp+4] / [esp+8] are the argument dwords (not popped)
#define M5F2480_0(NAME, TAG) __declspec(naked) void NAME() { __asm { push 0 } __asm { push 0 } __asm { push 0 } __asm { push eax } __asm { push TAG } \
    __asm { call H_5f2480 } __asm { add esp, 20 } __asm { ret } }
#define M5F2480_1(NAME, TAG) __declspec(naked) void NAME() { __asm { push 0 } __asm { push dword ptr [esp + 8] } __asm { push 1 } __asm { push eax } __asm { push TAG } \
    __asm { call H_5f2480 } __asm { add esp, 20 } __asm { ret } }
#define M5F2480_2(NAME, TAG) __declspec(naked) void NAME() { __asm { push dword ptr [esp + 8] } __asm { push dword ptr [esp + 8] } __asm { push 2 } __asm { push eax } \
    __asm { push TAG } __asm { call H_5f2480 } __asm { add esp, 20 } __asm { ret } }
M5F2480_1(M24C_5f2480, 0x24C)
M5F2480_2(M230_5f2480, 0x230)
M5F2480_1(M1D8_5f2480, 0x1D8)
M5F2480_1(M1E4_5f2480, 0x1E4)
M5F2480_1(M1B0_5f2480, 0x1B0)
M5F2480_1(M1C4_5f2480, 0x1C4)
M5F2480_0(M1C0_5f2480, 0x1C0)
uint32_t __cdecl M1945_5f2480(uint32_t a) { lab::rec(0x005A1945, nullptr, a); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F2480, 281, FUN_005f2480) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F2480;
    lab::Scene sc;
    sc.add(g_self_5f2480, sizeof g_self_5f2480);
    sc.global(0x0069D3EC, 0x10);
    sc.global(0x006CD1B0, 0xC0);
    lab::CallMocks cm;
    cm.mock(0x005F1D00, (void*)&lab::MockBool<0x005F1D00>::fn);
    cm.mock(0x005F2280, (void*)&lab::MockBool<0x005F2280>::fn);
    cm.mock(0x005A1945, (void*)&M1945_5f2480);
    cm.sites({0x005F2488, 0x005F24AE, 0x005F2501});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    auto P = [](void (*f)()) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(f)); };
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_5f2480, sizeof g_self_5f2480);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006CD24C, P(&M24C_5f2480));
        sc.setG<uint32_t>(0x006CD230, P(&M230_5f2480));
        sc.setG<uint32_t>(0x006CD1D8, P(&M1D8_5f2480));
        sc.setG<uint32_t>(0x006CD1E4, P(&M1E4_5f2480));
        sc.setG<uint32_t>(0x006CD1B0, P(&M1B0_5f2480));
        sc.setG<uint32_t>(0x006CD1C4, P(&M1C4_5f2480));
        sc.setG<uint32_t>(0x006CD1C0, P(&M1C0_5f2480));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_5f2480); }, [&] { return h2::impl::FUN_005f2480(g_self_5f2480, nullptr); });
    }
}
