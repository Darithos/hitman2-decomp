// Differential test: FUN_0040f570 (0x0040F570) against the original code: a __thiscall method, three stack arguments (RET 0xC): h = this.vf3(path) (call [vt+0x0C], 1 argument); if h == 0 return 0;
// this.vf14(h, buf, count) (call [vt+0x38], 3 arguments; result dead); return this.vf7(h) (call [vt+0x1C], 1 argument) in full EAX. All slots are mocks that pop what the real targets pop (0x0040EDD0 RET 4,
// 0x0040F1C0 RET 0xC, 0x0040EE10 = jmp CloseHandle with 1 argument) and log `this` and every argument. Slot 3 returns 0 about half of the time (else a random non-zero handle); slot 7 returns a random FULL EAX.
// The original re-reads the vtable pointer (`mov edx,[esi]`) before EVERY virtual call: the slot 3 mock sometimes swaps the object vtable for a second one, and the slot 14 mock for a third (the
// replacement slots log different ids), so an implementation that caches the vtable pointer logs another call and fails.
#include "lab.h"
#include "../../src/engine/FUN_0040f570.cpp"

namespace {
lab::MockVT* g_vtB = nullptr;
lab::MockVT* g_vtC = nullptr;
uint32_t __fastcall Slot3(void* self, void*, uint32_t path) {
    lab::rec(3, self, path);
    const uint32_t r = lab::ret32();
    if (r & 2u) lab::putp(self, 0, g_vtB->slot);
    return (r & 1u) ? (r | 4u) : 0u;
}
uint32_t __fastcall Slot14(void* self, void*, uint32_t h, uint32_t buf, uint32_t count) {
    lab::rec(14, self, h, buf, count);
    const uint32_t r = lab::ret32();
    if (r & 2u) lab::putp(self, 0, g_vtC->slot);
    return r;
}
uint32_t __fastcall Slot14B(void* self, void*, uint32_t h, uint32_t buf, uint32_t count) {
    lab::rec(214, self, h, buf, count);
    const uint32_t r = lab::ret32();
    if (r & 2u) lab::putp(self, 0, g_vtC->slot);
    return r;
}
} // namespace

LAB_TEST(0x0040F570, 53, FUN_0040f570) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040F570;
    lab::MockVT vt, vtB, vtC;
    g_vtB = &vtB;
    g_vtC = &vtC;
    vt.set(3, (void*)&Slot3);
    vt.set(14, (void*)&Slot14);
    vt.set(7, (void*)&lab::MockU32<7, uint32_t>::fn);
    vtB.set(3, (void*)&Slot3);
    vtB.set(14, (void*)&Slot14B);
    vtB.set(7, (void*)&lab::MockU32<207, uint32_t>::fn);
    vtC.set(3, (void*)&Slot3);
    vtC.set(14, (void*)&Slot14);
    vtC.set(7, (void*)&lab::MockU32<307, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t path = c.rng.u32(), buf = c.rng.u32(), count = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, path, buf, count); }, [&] { return h2::impl::FUN_0040f570(self, nullptr, path, buf, count); });
    }
}
