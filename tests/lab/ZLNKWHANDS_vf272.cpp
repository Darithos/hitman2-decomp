// Differential test: ZLNKWHANDS_vf272 (0x00484710) against the original code. Mocks: this->vf115(0x80200014) (slot 0x1CC/4, AL tested only: junk in bits 8..31), this->vf130(esi) (slot 0x208/4,
// FULL EAX tested: nonzero values with a zero low byte occur), attacker->vf196() (slot 0x310/4, returns a scripted type: all of 0..13, boundaries 7,8,9,10 and 255/256-ish), and the direct
// __fastcall(ECX, EDX) 0x005B2020 (call site 0x0048475E; logs both pointers; zero / non-zero). The vf115 and vf130 mocks scribble over the attacker's +4 field and the hit bytes so that the
// "read after the calls" order of the original is proven (hit[1] is re-read after vf130, attacker->+4 after vf115). attacker may be null (type 0, no virtual call). The `big` argument has
// junk in bits 8..31 (only AL counts). Every body part 0..9 and > 9 (up to 255) is driven with big / front both set and clear.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKWHANDS_vf272.cpp"

namespace {
uint8_t* g_hit = nullptr;
uint8_t* g_att = nullptr;
uint32_t g_type = 0;
uint32_t g_vf115 = 0;
uint32_t g_vf130 = 0;
uint32_t g_scribble = 0;
uint32_t __fastcall MockVf115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    lab::ret32();
    if (g_scribble & 1) { if (g_att) lab::put32(g_att, 4, lab::ret32()); }
    return g_vf115;
}
uint32_t __fastcall MockVf130(void* self, void*, uint32_t a) {
    lab::rec(130, self, a);
    if (g_scribble & 2) { if (g_hit) g_hit[1] = (uint8_t)lab::ret32(); }
    return g_vf130;
}
uint32_t __cdecl HVf196(void* self, uint32_t eaxIn) {
    lab::rec(196, self, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : g_type;                   // half of the time a callee that leaves EAX alone: `type` = the entry EAX (the attacker's vtable pointer)
}
__declspec(naked) void MockVf196() {                    // __thiscall, no stack argument, plain RET; returns its ENTRY EAX unchanged on some calls
    __asm {
        push eax
        push ecx
        call HVf196
        add  esp, 8
        ret
    }
}
uint32_t __fastcall Mock5B2020(const void* ecx, const void* edx) {
    lab::rec(0x005B2020, ecx, (uint32_t)(uintptr_t)edx);
    return lab::ret32() & 3 ? lab::ret32() | 0x100u : 0u;
}
} // namespace

LAB_TEST(0x00484710, 458, ZLNKWHANDS_vf272) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, void*);        // RET 12
    const Fn original = (Fn)0x00484710;
    lab::MockVT vtSelf, vtAtt;
    vtSelf.set(115, (void*)&MockVf115);
    vtSelf.set(130, (void*)&MockVf130);
    vtAtt.set(196, (void*)&MockVf196);
    lab::CallMocks cm;
    cm.mock(0x005B2020, (void*)&Mock5B2020);
    cm.sites({0x0048475E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t att[0x40];
    alignas(16) uint8_t hit[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(att, sizeof att);
    sc.add(hit, sizeof hit);
    static const uint32_t types[] = {0, 1, 7, 8, 9, 9, 9, 8, 8, 10, 0x109, 0xFFFFFFFFu, 0x80000009u};
    static const uint32_t v115[] = {0, 1, 0x100, 0xFFFFFF00u, 0x12345601u, 0xAB, 0xFFFFFFFFu};
    static const uint32_t v130[] = {0, 0, 1, 0x100, 0x80000000u, 0xFFFFFF00u, 0x12345678u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, att, sizeof att);
        lab::fill(c.rng, hit, sizeof hit);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(att, 0, vtAtt.slot);
        if (c.rng.below(5) == 0) lab::put32(att, 4, 0);                               // attacker->+4 == 0 -> "<NONAME>"
        uint8_t part = (uint8_t)c.rng.below(12);
        const uint32_t k = c.rng.below(20);
        if (k == 0) part = 0xFF; else if (k == 1) part = (uint8_t)(10 + c.rng.below(246)); else if (k == 2) part = 10;
        hit[0] = part;
        hit[1] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));                  // front flag: zero / any non-zero byte
        g_type = types[c.rng.below(sizeof types / sizeof types[0])];
        g_vf115 = v115[c.rng.below(sizeof v115 / sizeof v115[0])];
        g_vf130 = v130[c.rng.below(sizeof v130 / sizeof v130[0])];
        g_scribble = c.rng.u32();
        g_hit = hit; g_att = att;
        void* attacker = (c.rng.below(8) == 0) ? nullptr : att;
        uint32_t big = c.rng.coin() ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();      // low byte zero or random, junk above
        if (c.rng.below(4) == 0) big = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, hit, big, attacker); },
                  [&] { return h2::impl::ZLNKWHANDS_vf272(self, nullptr, hit, big, attacker); });
    }
}
