// Differential test: FUN_004a07c0 (0x004A07C0, __thiscall, one stack argument = the key, RET 4; `entryEax` path) against the original code, called through lab::EaxThunk with a random entry EAX.
// The list at this+0xAA (null in some cases) has a mock vtable: slots 17 / 18 / 21 (RET 4 each; custom mocks that never log the stack RefRun address). Slot 21 returns one of four element
// blocks or 0 (the walk ends at random); the elements' first two dwords come from a small pool shared with the key, so both compares, both orders and the "blank" (byte this+0xA1) / "unlink"
// branches are driven. Direct callee 0x004A0E40 (thiscall RET 4, site 0x004A0819): ECX = [e+0x14], arg = e. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_004a07c0.cpp"

namespace {
uint8_t* g_syc_07c0_el[4];
uint32_t __fastcall syc_07c0_M17(void* self, void*, uint32_t*) { lab::rec(17, self); return lab::ret32(); }
uint32_t __fastcall syc_07c0_M18(void* self, void*, uint32_t* p) { lab::rec(18, self); p[0] = lab::ret32(); p[1] = lab::ret32(); p[2] = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall syc_07c0_M21(void* self, void*, uint32_t* p) {
    lab::rec(21, self);
    p[0] = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r % 4u == 0u) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syc_07c0_el[(r >> 8) & 3u]));
}
} // namespace

LAB_TEST(0x004A07C0, 138, FUN_004a07c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004A07C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004A0E40, (void*)&lab::MockU32<0x004A0E40, uint32_t>::fn);
    cm.sites({0x004A0819});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t lst[0x40];
    alignas(16) uint8_t el[4][0x40];
    for (int k = 0; k < 4; ++k) g_syc_07c0_el[k] = el[k];
    lab::MockVT lvt;
    lvt.set(17, (void*)&syc_07c0_M17);
    lvt.set(18, (void*)&syc_07c0_M18);
    lvt.set(21, (void*)&syc_07c0_M21);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lst, sizeof lst);
    for (int k = 0; k < 4; ++k) sc.add(el[k], sizeof el[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lst, sizeof lst);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, el[k], sizeof el[k]);
            lab::put32(el[k], 0, c.rng.below(5));
            lab::put32(el[k], 4, c.rng.below(5));
        }
        lab::putp(self, 0xAA, (c.rng.below(8) == 0) ? nullptr : lst);
        lab::putp(lst, 0, lvt.slot);
        const uint32_t key = c.rng.below(5);
        const uint32_t k0 = c.rng.u32();
        th.set(k0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_004a07c0(self, k0, key); });
    }
}
