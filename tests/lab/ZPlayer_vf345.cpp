// Differential test: ZPlayer_vf345 (0x0045C5C0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the helper object = the ECX of 0x00424310 / 0x00424330 / 0x004206E0).
// Direct calls mocked: 0x00424310 (1 arg), 0x00424330 (1 arg, returns a mock object or null), 0x004206E0 (RET 0x10: 4 stack args, full random result). `this` has a mock vtable (slot 313 without args:
// zero half of the time, slot 345 with the object, slot 72 with 3 args), the 0x00424330 object has slot 70 (3 args). Two mocks switch the vtable pointers of `this` and of the 0x00424330 object to a second table
// (log ids +1000) at random and the 313 mock overwrites this+0x440 sometimes: the original re-reads this+0x440 and the vtable of `this` right after vf313 and then keeps that vtable (EBX) across 0x004206E0.
// The flag word has the 0x1800 bits clear / set in every combination; the object argument is null in a quarter of the cases.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf345.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objB = nullptr;
lab::MockVT* g_selfB = nullptr;
lab::MockVT* g_objVtB = nullptr;
void flipAll() {
    lab::putp(g_self, 0, g_selfB->slot);
    lab::putp(g_objB, 0, g_objVtB->slot);
}
uint32_t __fastcall M313(void* self, void*) {
    lab::rec(313, self);
    const uint32_t r = lab::ret32();
    if (r & 4) flipAll();
    if (r & 8) lab::put32(g_self, 0x440, lab::ret32());
    const uint32_t v = lab::ret32();
    return (r & 0x10) ? 0u : (v | 1u);                         // zero half of the time (the path that goes on), else non-zero (the early return)
}
uint32_t __fastcall M4206E0(void* self, void*, const void* a, uint32_t b, const void* c, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, c, d);
    const uint32_t r = lab::ret32();
    if (r & 4) flipAll();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045C5C0, 278, ZPlayer_vf345) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0045C5C0;
    alignas(16) uint8_t self[0x500];
    alignas(16) uint8_t argObj[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::g_retPtrs.assign({(void*)objB, (void*)nullptr, (void*)objB});
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, const void*>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x0045C62C, 0x0045C648, 0x0045C677, 0x0045C6A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfA, selfB, objA, objVtB;
    selfA.set(313, (void*)&M313);
    selfA.set(345, (void*)&lab::MockU32<345, const void*>::fn);
    selfA.set(72, (void*)&lab::MockU32<72, const void*, uint32_t, uint32_t>::fn);
    selfB.set(313, (void*)&M313);
    selfB.set(345, (void*)&lab::MockU32<1345, const void*>::fn);
    selfB.set(72, (void*)&lab::MockU32<1072, const void*, uint32_t, uint32_t>::fn);
    objA.set(70, (void*)&lab::MockU32<70, uint32_t, uint32_t, uint32_t>::fn);
    objVtB.set(70, (void*)&lab::MockU32<1070, uint32_t, uint32_t, uint32_t>::fn);
    g_self = self; g_objB = objB; g_selfB = &selfB; g_objVtB = &objVtB;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(argObj, sizeof argObj);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, argObj, sizeof argObj);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, selfA.slot);
        lab::putp(argObj, 0, objA.slot);
        lab::putp(objB, 0, objA.slot);
        uint32_t flags = lab::get32(self, 0x440) & ~0x1800u;
        switch (c.rng.below(4)) {
            case 1: flags |= 0x800u; break;
            case 2: flags |= 0x1000u; break;
            case 3: flags |= 0x1800u; break;
            default: break;
        }
        lab::put32(self, 0x440, flags);
        void* const arg = c.rng.below(4) == 0 ? nullptr : (void*)argObj;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZPlayer_vf345(self, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
    g_self = g_objB = nullptr;
}
