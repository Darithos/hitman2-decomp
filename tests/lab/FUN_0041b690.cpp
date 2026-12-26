// Differential test: FUN_0041B690 (0x0041B690) against the original code. __thiscall, one stack argument (RET 4: the payload size a1); EAX = block + 0x20. Mocks: the manager's slots 57 (+0xE4, lock) / 56 (+0xE0, unlock) (no
// args), the CRT allocator 0x005A0D7B (mocked at 0x0041B6AE: cdecl 1 arg, returns the block) and the pool 0x005B9C80 (0x0041B6CC: thiscall on [this+0x31], 1 arg, RET 4, returns the block), the registration helper
// 0x0041ACA0 (0x0041B738 / 0x0041B74A: RET 4, logs ecx and the argument). The block (header, 0xED fill, guard dword at blk+0x20+a1 and the list links) and the manager's fields are compared in the post-state; the previous
// block (null a quarter of the time) is re-registered. Sizes 0 .. 0x7F around the dword-fill remainders (a1 & 3).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0041b690.cpp"

namespace {
alignas(16) uint8_t Tbm_self[0x60], Tbm_blk[0x140], Tbm_prev[0x40], Tbm_pool[0x20];
lab::MockVT Tbm_vt;
uint32_t __fastcall Tbm_M57(void* self, void*) { lab::rec(57u, self); return lab::ret32(); }
uint32_t __fastcall Tbm_M56(void* self, void*) { lab::rec(56u, self); return lab::ret32(); }
uint32_t __cdecl Tbm_M5a0d7b(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tbm_blk)); }
uint32_t __fastcall Tbm_M5b9c80(void* self, void*, uint32_t n) { lab::rec(0x005B9C80u, self, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tbm_blk)); }
uint32_t __fastcall Tbm_M41aca0(void* self, void*, uint32_t p) { lab::rec(0x0041ACA0u, self, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x0041B690, 211, FUN_0041b690) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0041B690;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&Tbm_M5a0d7b);
    cm.mock(0x005B9C80, (void*)&Tbm_M5b9c80);
    cm.mock(0x0041ACA0, (void*)&Tbm_M41aca0);
    cm.sites({0x0041B6AE, 0x0041B6CC, 0x0041B738, 0x0041B74A});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tbm_vt.set(57, (void*)&Tbm_M57);
    Tbm_vt.set(56, (void*)&Tbm_M56);
    lab::Scene sc;
    sc.add(Tbm_self, sizeof Tbm_self);
    sc.add(Tbm_blk, sizeof Tbm_blk);
    sc.add(Tbm_prev, sizeof Tbm_prev);
    sc.add(Tbm_pool, sizeof Tbm_pool);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tbm_self, sizeof Tbm_self);
        lab::fill(c.rng, Tbm_blk, sizeof Tbm_blk);
        lab::fill(c.rng, Tbm_prev, sizeof Tbm_prev);
        lab::fill(c.rng, Tbm_pool, sizeof Tbm_pool);
        lab::putp(Tbm_self, 0, Tbm_vt.slot);
        Tbm_self[0x30] = c.rng.below(2) ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        lab::putp(Tbm_self, 0x31, Tbm_pool);
        lab::putp(Tbm_self, 0x1C, c.rng.below(4) == 0 ? nullptr : (void*)Tbm_prev);
        const uint32_t a1 = c.rng.below(5) == 0 ? c.rng.below(8) : c.rng.below(0x80);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tbm_self, a1); }, [&] { return h2::impl::FUN_0041b690(Tbm_self, nullptr, a1); });
    }
}
