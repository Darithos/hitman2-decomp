// Differential test: ZHM2MovementStand_WantControl (0x0052A400, __thiscall, 3 stack arguments, RET 12) against the original code. 0x00457C30 (RET 12,
// mocked at 0x0052A4F6) and 0x0052B110 (thiscall, RET 12, mocked at 0x0052A511) are naked pass-through mocks: they log ECX and the 3 arguments and return
// their ENTRY EAX with a scripted AL (0 / 1 / random) or a random EAX (0x00457C30's real code is `mov al,1 ; ret 0xc`). The hitman h = [this+0x244] and
// the g_pSysInterface block live in ONE arena, so that h+0xD6E == [0x006A8C64]+0x38 (the alias exit) happens in a share of the cases. The flag word
// f = [[this+4]+0x440] and h+0xB61 / h+0xB75 / h+0xD5A / h+0x11F0 get their tested bits forced on and off. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2MovementStand_WantControl.cpp"

namespace {
alignas(16) uint8_t Twc_this[0x400], Twc_q[0x460], Twc_arena[0x3000];
uint32_t __cdecl Twc_PassC(uint32_t id, void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t inEax) {
    lab::rec(id, self, a, b, c);
    const uint32_t m = lab::ret32() % 3u;
    const uint32_t al = m == 0 ? 0u : (m == 1 ? 1u : (lab::ret32() & 0xFFu));
    const uint32_t base = (lab::ret32() & 1) ? inEax : lab::ret32();
    return (base & 0xFFFFFF00u) | al;
}
__declspec(naked) void Twc_M7C30() {
    __asm {
        push eax
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push 0x00457C30
        call Twc_PassC
        add esp, 24
        ret 12
    }
}
__declspec(naked) void Twc_MB110() {
    __asm {
        push eax
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push 0x0052B110
        call Twc_PassC
        add esp, 24
        ret 12
    }
}
void Twc_bit(lab::Rng& r, uint8_t* p, size_t off, uint32_t mask) { uint32_t v = lab::get32(p, off); v = r.below(2) ? (v | mask) : (v & ~mask); lab::put32(p, off, v); }
}

LAB_TEST(0x0052A400, 365, ZHM2MovementStand_WantControl) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052A400;
    lab::CallMocks cm;
    cm.mock(0x00457C30, (void*)&Twc_M7C30);
    cm.mock(0x0052B110, (void*)&Twc_MB110);
    cm.sites({0x0052A4F6, 0x0052A511});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(Twc_this, sizeof Twc_this);
    sc.add(Twc_q, sizeof Twc_q);
    sc.add(Twc_arena, sizeof Twc_arena);
    uint8_t* const h = Twc_arena;
    sc.globalPtr(0x006A8C64, Twc_arena + 0x1800, 0);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, Twc_this, sizeof Twc_this);
        lab::fill(c.rng, Twc_q, sizeof Twc_q);
        lab::fill(c.rng, Twc_arena, sizeof Twc_arena);
        const bool alias = c.rng.below(6) == 0;
        sc.globalPtr(0x006A8C64, alias ? h + 0xD6E - 0x38 : Twc_arena + 0x1800, 0);
        lab::putp(Twc_this, 0x4, Twc_q);
        lab::putp(Twc_this, 0x244, h);
        if (c.rng.below(8) != 0) lab::put32(h, 0xD5A, 0);
        if (c.rng.below(4) != 0) { Twc_this[0x36B] = 0; Twc_this[0x36A] = 0; }
        else if (c.rng.below(2)) Twc_this[0x36B] = 0;
        Twc_bit(c.rng, h, 0xB61, 0x20);
        Twc_bit(c.rng, Twc_q, 0x440, 0x1);
        if (c.rng.below(4) != 0) Twc_q[0x440] &= ~0x80;
        if (c.rng.below(2)) { Twc_q[0x441] &= ~0x60; } else Twc_bit(c.rng, Twc_q, 0x440, 0x2000);
        Twc_bit(c.rng, Twc_q, 0x440, 0x10000);
        Twc_bit(c.rng, Twc_q, 0x440, 0x400);
        Twc_bit(c.rng, h, 0xB75, 0x10000);
        Twc_bit(c.rng, h, 0xB75, 0x4000);
        Twc_bit(c.rng, h, 0xB75, 0x2000);
        if (c.rng.below(2)) lab::put32(h, 0x11F0, 1);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Twc_this, a1, a2, a3); }, [&] { return h2::impl::ZHM2MovementStand_WantControl(Twc_this, nullptr, a1, a2, a3); });
    }
}
