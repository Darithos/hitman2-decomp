// Differential test: ZLNKOBJ_vf173 (0x0047CA40) against the original code. Lab v2: all seven direct calls are mocked (tests/lab/callmock.h).
//  * 0x004347F0 (node valid?) is zero about half of the time, so the node loop runs 0..n times; 0x005BB070 (next node) returns one of three node blocks or null;
//  * 0x00619070 (CRT _strcmpi, cdecl) says "equal" one time in three;
//  * 0x00404C80 is a one-byte `ret` in the real exe, so its mock is a naked pass-through of EAX that only logs ECX: the final EAX (full 32 bits) is compared, which proves
//    the found path returns (the second name lookup & 0xFFFFFF00) | 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf173.cpp"

namespace {
int __cdecl M619070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, reinterpret_cast<uint32_t>(a), reinterpret_cast<uint32_t>(b));
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0 : static_cast<int>(lab::ret32() | 1u);
}
void __cdecl H404C80(void* ecxv) { lab::rec(0x00404C80, ecxv); }
__declspec(naked) void M404C80() {          // __thiscall, no arguments, RET 0, EAX untouched (like the real `ret`)
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 4
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x0047CA40, 147, ZLNKOBJ_vf173) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0047CA40;
    lab::MockVT vt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    vt.set(171, (void*)&lab::MockU32<171, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x004347F0, (void*)&lab::MockZ<0x004347F0>::fn);
    cm.mock(0x005BDED0, (void*)&lab::MockU32<0x005BDED0>::fn);
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005BB070, (void*)&lab::MockPtr<0x005BB070>::fn);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x0047CA5D, 0x0047CA71, 0x0047CA77, 0x0047CA85, 0x0047CA8E, 0x0047CAAF, 0x0047CABA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tmpl[0x80];
    alignas(16) uint8_t flags[0x40];
    alignas(16) uint8_t nodes[3][0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tmpl, sizeof tmpl);
    sc.add(flags, sizeof flags);
    for (auto& n : nodes) sc.add(n, sizeof n);
    lab::g_retPtrs = {nodes[0], nodes[1], nodes[2], nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::fill(c.rng, flags, sizeof flags);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::putp(self, 0, vt.slot);
        lab::putp(tmpl, 0xC, flags);
        lab::put32(flags, 0x23, (c.rng.below(6) == 0) ? (lab::get32(flags, 0x23) & ~0x100000u) : (lab::get32(flags, 0x23) | 0x100000u));
        lab::put32(tmpl, 0x54, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)nodes[c.rng.below(3)]);
        void* const arg = (c.rng.below(12) == 0) ? nullptr : (void*)tmpl;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZLNKOBJ_vf173(self, nullptr, arg); });
    }
}
