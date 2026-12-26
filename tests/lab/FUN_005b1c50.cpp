// Differential test: FUN_005b1c50 (0x005B1C50, __thiscall (a, n1, tag, n2, b), RET 0x14; EAX = the callee's result) against the original code. The original builds an alloca'd message
// {n1, tag, n2, a[0..n1), b[0..n2)} and calls 0x005B1CC0 (__thiscall, RET 4; site 0x005B1CAE, mocked) with EAX = the buffer address. The mock is a naked pass-through: it logs ECX, a hash of the
// packed message bytes (header + payloads, not the rounding padding) and whether its entry EAX equals the buffer pointer; it returns a sentinel when EAX == buffer (the stack addresses of the two runs
// differ, so the raw pointer cannot be compared), else its entry EAX / a random value. 0x005A1750 (stack probe) runs for real. n1, n2 in 0..0x60 (all residues mod 4).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1c50.cpp"

namespace {
uint32_t __cdecl H1cc0(uint32_t eaxIn, void* ecxIn, uint32_t buf) {
    const uint8_t* p = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(buf));
    const uint32_t n1 = lab::get32(p, 0), tag = lab::get32(p, 4), n2 = lab::get32(p, 8);
    uint32_t h = 2166136261u;
    for (uint32_t k = 0; k < 12u + n1 + n2; ++k) h = (h ^ p[k]) * 16777619u;
    lab::rec(0x005B1CC0u, ecxIn, h, n1, tag, n2, (uint32_t)(eaxIn == buf));
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn == buf ? 0xB0FFB0FFu : eaxIn;
    return lab::ret32();
}
__declspec(naked) void M1cc0() {     // __thiscall, 1 stack arg (buf), RET 4, EAX = entry value
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H1cc0
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x005B1C50, 111, FUN_005b1c50) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, uint32_t, uint32_t, const void*);
    const Fn original = (Fn)0x005B1C50;
    lab::CallMocks cm;
    cm.mock(0x005B1CC0, (void*)&M1cc0);
    cm.sites({0x005B1CAE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t sa[0x80];
    alignas(16) uint8_t sb[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sa, sizeof sa);
    sc.add(sb, sizeof sb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sa, sizeof sa);
        lab::fill(c.rng, sb, sizeof sb);
        const uint32_t n1 = c.rng.below(0x61), n2 = c.rng.below(0x61), tag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, sa, n1, tag, n2, sb); }, [&] { return h2::impl::FUN_005b1c50(self, nullptr, sa, n1, tag, n2, sb); });
    }
}
