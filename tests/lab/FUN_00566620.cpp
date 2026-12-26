// Differential test: FUN_00566620 (0x00566620) against the original code.
//   0x00461A50  __thiscall(ECX = [this+0x14], uint32_t* v), RET 4 (read from its bytes): mocked; logs ECX and the three dwords of v (v is a frame address, so it is compared by value)
//   vf13        slot 13 (`call [edx+0x34]`) of the third parameter's object, no stack argument (no push before it; the original's [esp+0x14] store after it and its
//               `add esp,0xC ; ret 4` epilogue balance only with 0 popped): naked pass-through mock that returns its entry EAX (the record pointer) a third of the time
//   [0x006A8C88] the null-handler hook: a __cdecl mock with no argument (its result is never used); always set (the INT3 paths of a null hook are not driven)
// The parameter list fixture: params = { obj B, list }, list = { &holder, first, count }, holder = { records }, records = 8-byte { value, type byte }.
// The list sits in an arena at a chosen low address byte, so the hook path (record = params, type byte = low byte of the list pointer) takes both type branches.
// Generated from the verified model of its sibling set (src/engine/FUN_00566410.cpp) by a script: the same 231 bytes, only the start
// address and the rel32 of the direct call at +0xD9 differ (callee 0x00461A50 instead of 0x00461910); checked line by line against decomp/lab/00566620.asm.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00566620.cpp"

namespace {
uint32_t __fastcall FUN_00566620_M461A50(void* self, void*, const uint32_t* v) {
    lab::rec(0x00461A50, self, v[0], v[1], v[2]);
    return lab::ret32();
}
uint32_t __cdecl FUN_00566620_MHook() {
    lab::rec(0x006A8C88, nullptr);
    return lab::ret32();
}
uint32_t __cdecl FUN_00566620_HVf13(void* ecxv, uint32_t eaxIn) {
    lab::rec(13, ecxv);
    const uint32_t r = lab::ret32();
    return (r % 3u == 0u) ? eaxIn : r;
}
__declspec(naked) void FUN_00566620_MVf13() {          // __thiscall, no stack arguments, RET 0; returns its entry EAX a third of the time
    __asm {
        push eax
        push ecx
        call FUN_00566620_HVf13
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00566620, 231, FUN_00566620) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00566620;
    lab::CallMocks cm;
    cm.mock(0x00461A50, (void*)&FUN_00566620_M461A50);
    cm.sites({0x005666F9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(13, (void*)&FUN_00566620_MVf13);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t params[0x10];
    alignas(256) uint8_t arena[0x200];
    alignas(16) uint8_t holder[0x10];
    alignas(16) uint8_t records[0x60];
    alignas(16) uint8_t objA[0x10];
    alignas(16) uint8_t objB[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(params, sizeof params);
    sc.add(arena, sizeof arena);
    sc.add(holder, sizeof holder);
    sc.add(records, sizeof records);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, params, sizeof params);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, records, sizeof records);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&FUN_00566620_MHook)));
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        // the list at a low address byte of 0x00, 0x01 or random (the type byte read on the hook path)
        const uint32_t pick = c.rng.below(3);
        const uint32_t low = pick == 0 ? 0x00u : pick == 1 ? 0x01u : (c.rng.u32() & 0xFFu);
        const uint32_t abase = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arena));
        const uint32_t off = (low - abase) & 0xFFu;
        uint8_t* list = arena + off;
        const uint32_t first = c.rng.below(5);
        const uint32_t cpick = c.rng.below(6);
        const uint32_t count = cpick < 4 ? cpick : (cpick == 4 ? 0xFFFFFFFFu : (c.rng.u32() | 4u));
        lab::putp(list, 0, holder);
        lab::put32(list, 4, first);
        lab::put32(list, 8, count);
        lab::putp(holder, 0, records);
        for (unsigned r = 0; r < 12; ++r) {
            const uint32_t t = c.rng.below(4);
            records[r * 8 + 4] = t == 0 ? 0u : t == 1 ? 1u : static_cast<uint8_t>(c.rng.u32() | 2u);
        }
        lab::putp(records, (first + 2) * 8, objA);
        lab::putp(params, 0, objB);
        lab::putp(params, 4, list);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, params); },
                  [&] { return h2::impl::FUN_00566620(self, nullptr, params); });
    }
}
