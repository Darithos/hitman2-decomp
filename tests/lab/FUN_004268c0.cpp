// Differential test: FUN_004268c0 (0x004268C0) against the original code. __thiscall, 2 stack args (ctx, geom), RET 8.
// Mocks (arity of direct callees from their own RET n; virtual receivers are of unknown class, pop counts from the original's frame, see the src header):
//   0x00472240 (__thiscall, RET, 4 bytes): logs ECX; the first call per run returns a random base (only the signed index of step 2 uses it), the second the test's base (bit index in range).
//   0x0040D7D0 (__thiscall, RET): logs ECX (the EAX of the list's slot 20) and returns the `obj` block.
//   0x0042BF00 (__thiscall, RET 4): logs ECX (stream) and its arg.
//   0x004268C0 (the recursive call, __thiscall RET 8): MockU32 logs ECX (this), ctx, child; returns a random full EAX (the function's result when the child loop runs).
//   stream (= [ctx]): slots 2 and 10 (1 arg) MockU32; slot 4 (2 args: ptr, len) logs len, the dword behind ptr and ptr's offset inside `obj` (or 0xEEEE for a stack local, whose
//   address differs between the runs).
//   list ([[e+0x10]+8]): slot 5 (no arg, zero or not), slot 18 (1 arg: writes cur), slot 20 (1 arg: writes cur, non-zero for a scripted number of calls then 0, rule (z); returns a
//   random EAX that is the next 0x0040D7D0 receiver).
//   obj: slot 4 (1 arg), slot 2 (1 arg: clears bit 0x40 of obj+8 on some calls, so both sides of the re-test at 0x004269F9 run).
//   [0x006A8C88] (global, declared): a non-null __cdecl handler mock (logs); the null case is the INT3 (not driven: cov_waiver).
// List mocks write what the real REFTAB methods write (slot 18: 12 bytes head / 0 / 1, slot 20 / 21: 8; lab::refRunInit / refRunNext; refRunSeen logs
// the iterator's upper dwords), so an iterator declared too small is overrun as in the game (round r1226a, live run 2026-12-25).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004268c0.cpp"

namespace {
int gbf_68c0_left = 0, gbf_68c0_baseCalls = 0;
uint32_t gbf_68c0_base = 0;
uint8_t* gbf_68c0_obj = nullptr;
uint32_t __fastcall gbf_68c0_Base(void* s, void*) {
    lab::rec(0x00472240, s);
    const uint32_t r = lab::ret32();
    return gbf_68c0_baseCalls++ == 0 ? r : gbf_68c0_base;
}
uint32_t __fastcall gbf_68c0_Obj(void* s, void*) { lab::rec(0x0040D7D0, s); return (uint32_t)(uintptr_t)gbf_68c0_obj; }
uint32_t __fastcall gbf_68c0_Write(void* s, void*, uint32_t p, uint32_t len) {
    const uint32_t off = (p >= (uint32_t)(uintptr_t)gbf_68c0_obj && p < (uint32_t)(uintptr_t)gbf_68c0_obj + 0x80) ? p - (uint32_t)(uintptr_t)gbf_68c0_obj : 0xEEEEu;
    lab::rec(4, s, off, len, lab::get32((void*)(uintptr_t)p, 0));
    return lab::ret32();
}
uint32_t __fastcall gbf_68c0_V5(void* s, void*) { lab::rec(5, s); const uint32_t r = lab::ret32(); return (r & 3) == 0 ? 0u : r | 1u; }
uint32_t __fastcall gbf_68c0_V18(void* s, void*, uint32_t p) { lab::rec(18, s, p == 0); lab::refRunInit((void*)(uintptr_t)p, lab::ret32()); return lab::ret32(); }
uint32_t __fastcall gbf_68c0_V20(void* s, void*, uint32_t p) {
    lab::rec(20, s, p == 0);
    lab::refRunSeen((void*)(uintptr_t)p);
    const uint32_t v = gbf_68c0_left > 0 ? (lab::ret32() | 1u) : 0u;
    --gbf_68c0_left;
    lab::refRunNext((void*)(uintptr_t)p, v, lab::get32((void*)(uintptr_t)p, 4) + 1u);
    return lab::ret32();
}
uint32_t __fastcall gbf_68c0_ObjV2(void* s, void*, uint32_t a) {
    lab::rec(0x1002, s, a);
    if (lab::ret32() & 1) lab::put32(s, 8, lab::get32(s, 8) & ~0x40u);
    return lab::ret32();
}
void __cdecl gbf_68c0_Hook() { lab::rec(0x006A8C88, nullptr); }
} // namespace

LAB_TEST(0x004268C0, 700, FUN_004268c0) {
    lab::FrameWatch(true);
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x004268C0;
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&gbf_68c0_Base);
    cm.mock(0x0040D7D0, (void*)&gbf_68c0_Obj);
    cm.mock(0x0042BF00, (void*)&lab::MockU32<0x0042BF00, uint32_t>::fn);
    cm.mock(0x004268C0, (void*)&lab::MockU32<0x004268C0, uint32_t, uint32_t>::fn);
    cm.sites({0x004268D0, 0x004268DC, 0x00426992, 0x00426AA4, 0x00426B66});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], ctx[0x10], bits[0x48], stream[0x10], geom[0x70], e[0x60], e10[0x10], list[0x10], ec[0x30], obj[0x80], o6a[0x10], kid[3][0x70];
    gbf_68c0_obj = obj;
    lab::MockVT vtS, vtL, vtO;
    vtS.set(2, (void*)&lab::MockU32<2, uint32_t>::fn);
    vtS.set(10, (void*)&lab::MockU32<10, uint32_t>::fn);
    vtS.set(4, (void*)&gbf_68c0_Write);
    vtL.set(5, (void*)&gbf_68c0_V5);
    vtL.set(18, (void*)&gbf_68c0_V18);
    vtL.set(20, (void*)&gbf_68c0_V20);
    vtO.set(4, (void*)&lab::MockU32<0x1004, uint32_t>::fn);
    vtO.set(2, (void*)&gbf_68c0_ObjV2);
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(ctx, sizeof ctx); sc.add(bits, sizeof bits); sc.add(stream, sizeof stream); sc.add(geom, sizeof geom);
    sc.add(e, sizeof e); sc.add(e10, sizeof e10); sc.add(list, sizeof list); sc.add(ec, sizeof ec); sc.add(obj, sizeof obj); sc.add(o6a, sizeof o6a);
    sc.add(kid, sizeof kid);
    sc.global(0x006A8C88, 4);

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, ctx, sizeof ctx); lab::fill(c.rng, bits, sizeof bits); lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, geom, sizeof geom); lab::fill(c.rng, e, sizeof e); lab::fill(c.rng, e10, sizeof e10); lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, ec, sizeof ec); lab::fill(c.rng, obj, sizeof obj); lab::fill(c.rng, o6a, sizeof o6a); lab::fill(c.rng, kid, sizeof kid);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&gbf_68c0_Hook);
        lab::putp(ctx, 0, stream);
        lab::putp(ctx, 8, bits);
        lab::putp(stream, 0, vtS.slot);
        lab::putp(list, 0, vtL.slot);
        lab::putp(obj, 0, vtO.slot);
        lab::putp(obj, 0x6A, o6a);
        if (c.rng.coin()) lab::put32(obj, 0x28, 0);
        // geom - base: 0 .. 511 records (+ a remainder) so the cleared bit lies inside `bits`
        gbf_68c0_base = (uint32_t)(uintptr_t)geom - (c.rng.below(512) * 112u + c.rng.below(112));
        const uint32_t shape = c.rng.below(16);
        lab::putp(geom, 0x54, shape == 0 ? nullptr : (void*)e);
        lab::putp(e, 0x10, shape == 1 ? nullptr : (void*)e10);
        lab::putp(e10, 8, shape == 2 ? nullptr : (void*)list);
        lab::putp(e, 0x0C, ec);
        uint32_t fl = lab::get32(ec, 0x23);
        fl = c.rng.coin() ? (fl | 0x100000u) : (fl & ~0x100000u);
        lab::put32(ec, 0x23, fl);
        const uint32_t nk = c.rng.below(4);
        lab::putp(e, 0x50, nk ? (void*)kid[0] : nullptr);
        for (uint32_t k = 0; k < 3; ++k) lab::putp(kid[k], 0x60, k + 1 < nk ? (void*)kid[k + 1] : nullptr);
        const int n = (int)c.rng.below(4);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { gbf_68c0_left = n; gbf_68c0_baseCalls = 0; return original(self, ctx, geom); },
                  [&] { gbf_68c0_left = n; gbf_68c0_baseCalls = 0; return h2::impl::FUN_004268c0(self, nullptr, ctx, geom); });
    }
}
