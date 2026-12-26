// Differential test: FUN_005b6fa0 (0x005B6FA0, __stdcall(a), RET 4) against the original: `return [[a]+0xC] & 0x10`. `a` points at a slot holding the address of an
// object whose +0xC dword is random, with bit 4 forced set / clear on alternate cases. ECX is random on entry (not read). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b6fa0.cpp"

LAB_TEST(0x005B6FA0, 15, FUN_005b6fa0) {
    typedef uint32_t(__thiscall * Fn)(void*, void**);   // ECX is unread: the thiscall typedef passes a random ECX and the argument on the stack
    const Fn original = (Fn)0x005B6FA0;
    alignas(16) uint8_t obj[0x20];
    void* slot[2];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(slot, sizeof slot);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        uint32_t f = lab::get32(obj, 0xC);
        f = (i & 1) ? (f | 0x10u) : (f & ~0x10u);
        lab::put32(obj, 0xC, f);
        slot[0] = obj;
        slot[1] = (void*)(uintptr_t)c.rng.u32();
        void* ecx = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, slot); }, [&] { return h2::impl::FUN_005b6fa0(ecx, nullptr, slot); });
    }
}
