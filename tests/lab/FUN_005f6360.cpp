// Differential test: FUN_005f6360 (0x005F6360) against the original code.
// The list at this+0x1212 gets a mock vtable whose Next (slot 20) returns one of three element blocks and ends the walk (iterator
// dword 0 = 0) a third of the time; the element lists (element+8), the sub-lists (element+0x160, null half of the time) and the list at
// this+0x12BE share a second mock vtable (Begin 18 fills the iterator, Next 20 returns a scripted value and ends a quarter of the time,
// Remove 17, scalar deleting destructor 0 with its argument). Iterator pointers are frame addresses (different in the two runs): the
// mocks log the receiver only. Direct callees: 0x005F5000 / 0x005F6510 __thiscall no args (MockU32 logs ECX), 0x005F4400 __cdecl(p).
// this+0x136E is zero a quarter of the time. Full EAX and all blocks compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f6360.cpp"

namespace {
uint8_t* FUN_005f6360_elems[3];
uint32_t __fastcall FUN_005f6360_MBegin(void* self, void*, void* it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(it, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall FUN_005f6360_MNext(void* self, void*, void* it) {
    lab::rec(20u, self);
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r & 3) ? (r | 1u) : 0u);
    return lab::ret32();
}
uint32_t __fastcall FUN_005f6360_MNextElem(void* self, void*, void* it) {
    lab::rec(0x120u, self);
    const uint32_t r = lab::ret32();
    lab::put32(it, 0, (r % 3u) ? (r | 1u) : 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(FUN_005f6360_elems[(r >> 8) % 3u]));
}
uint32_t __fastcall FUN_005f6360_MRemove(void* self, void*, void* /*it*/) {
    lab::rec(17u, self);
    return lab::ret32();
}
uint32_t __fastcall FUN_005f6360_MDtor(void* self, void*, uint32_t flags) {
    lab::rec(0u, self, flags);
    return lab::ret32();
}
uint32_t __cdecl FUN_005f6360_MFree(uint32_t p) {
    lab::rec(0x005F4400, nullptr, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F6360, 420, FUN_005f6360) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F6360;
    lab::CallMocks cm;
    cm.mock(0x005F5000, (void*)&lab::MockU32<0x005F5000>::fn);
    cm.mock(0x005F6510, (void*)&lab::MockU32<0x005F6510>::fn);
    cm.mock(0x005F4400, (void*)&FUN_005f6360_MFree);
    cm.sites({0x005F636D, 0x005F63D1, 0x005F6425, 0x005F644D, 0x005F6453, 0x005F64A1, 0x005F64DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t self[0x1380];
    alignas(16) static uint8_t elems[3][0x170];
    alignas(16) uint8_t subs[3][0x10];
    for (int k = 0; k < 3; ++k) FUN_005f6360_elems[k] = elems[k];
    lab::MockVT ovt;
    ovt.set(18, (void*)&FUN_005f6360_MBegin);
    ovt.set(20, (void*)&FUN_005f6360_MNextElem);
    ovt.set(17, (void*)&FUN_005f6360_MRemove);
    lab::MockVT gvt;
    gvt.set(18, (void*)&FUN_005f6360_MBegin);
    gvt.set(20, (void*)&FUN_005f6360_MNext);
    gvt.set(17, (void*)&FUN_005f6360_MRemove);
    gvt.set(0, (void*)&FUN_005f6360_MDtor);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 3; ++k) sc.add(elems[k], sizeof elems[k]);
    for (int k = 0; k < 3; ++k) sc.add(subs[k], sizeof subs[k]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t sel = c.rng.u32();
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, elems[k], sizeof elems[k]);
            lab::fill(c.rng, subs[k], sizeof subs[k]);
            lab::putp(elems[k], 8, gvt.slot);
            lab::putp(elems[k], 0x160, ((sel >> k) & 1) ? nullptr : (void*)subs[k]);
            lab::putp(subs[k], 0, gvt.slot);
        }
        lab::putp(self, 0x1212, ovt.slot);
        lab::putp(self, 0x12BE, gvt.slot);
        if (((sel >> 4) & 3) == 0) lab::put32(self, 0x136E, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f6360(self, nullptr); });
    }
}
