// Differential test: ZWinGfxHandler_vf177 (0x004BC350) against the original code. Lab v2: four mock objects with vtable mocks and one direct call mock.
//   factory  slot 158 (4 stack args 0x68AC30 / 0x68AC3C / 0 / 1)  -> returns the child, or 0 about 1/4 of the time (the early exit: EAX must be 0)
//   this     slot 175 (child, a1) -> returns `res`; it rewrites child dwords that the original has ALREADY stored (+0x90, +0xA0) and the flag byte +0x8B: wrong order shows in the post-state
//   res      slot 146 (0x2F), slot 143 (a3) -> log only (143 rewrites a child dword too)
//   child    slot 187 (a2), 82, 83, 180 (1) -> each logs and rewrites a different child field (and 83 switches the child's vtable pointer to a second mock vtable half of the time:
//            the original re-reads the vtable pointer before EVERY call, so the following call 180 is then dispatched through the other vtable)
//   0x005BBFA0 (ECX = child->8, args 0x800000 / 0), __thiscall RET 8: logs; the original reads [child+8] AFTER vf82, which rewrites it about half of the time
// EAX is compared in full (the child pointer or 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZWinGfxHandler_vf177.cpp"

namespace {
uint8_t* g_child = nullptr;
uint8_t* g_res = nullptr;
lab::MockVT* g_vtC2 = nullptr;
typedef uint32_t U;

void* __fastcall MockF158(void* self, void*, U a, U b, U c, U d) {
    lab::rec(158, self, a, b, c, d);
    const U r = lab::ret32();
    return (r & 3) == 0 ? nullptr : g_child;
}
void* __fastcall MockF175(void* self, void*, void* child, U a1) {
    lab::rec(175, self, child, a1);
    if (lab::ret32() & 1) lab::put32(g_child, 0x90, lab::ret32());
    if (lab::ret32() & 1) lab::put32(g_child, 0xA0, lab::ret32());
    if (lab::ret32() & 1) g_child[0x8B] = (uint8_t)lab::ret32();
    return g_res;
}
U __fastcall MockF146(void* self, void*, U a) {
    lab::rec(146, self, a);
    lab::put32(g_res, 0x20, lab::ret32());
    return lab::ret32();
}
U __fastcall MockF143(void* self, void*, U a) {
    lab::rec(143, self, a);
    if (lab::ret32() & 1) lab::put32(g_child, 0x98, lab::ret32());
    return lab::ret32();
}
U __fastcall MockF187(void* self, void*, U a) {
    lab::rec(187, self, a);
    lab::put32(self, 0x30, lab::ret32());
    return lab::ret32();
}
U __fastcall MockF82(void* self, void*) {
    lab::rec(82, self);
    if (lab::ret32() & 1) lab::put32(self, 8, lab::ret32());              // the ECX of the 0x005BBFA0 call is read after this
    return lab::ret32();
}
U __fastcall MockF83(void* self, void*) {
    lab::rec(83, self);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtC2->slot);
    return lab::ret32();
}
U __fastcall MockF180(void* self, void*, U a) {
    lab::rec(180, self, a);
    lab::put32(self, 0x34, lab::ret32());
    return lab::ret32();
}
U __fastcall MockF180b(void* self, void*, U a) {                           // the same slot of the second child vtable
    lab::rec(0x1180, self, a);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BC350, 245, ZWinGfxHandler_vf177) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, U, U, U);
    const Fn original = (Fn)0x004BC350;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.sites({0x004BC414});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    static lab::MockVT vtSelf, vtFac, vtRes, vtC, vtC2;
    vtSelf.set(175, (void*)&MockF175);
    vtFac.set(158, (void*)&MockF158);
    vtRes.set(146, (void*)&MockF146);
    vtRes.set(143, (void*)&MockF143);
    vtC.set(187, (void*)&MockF187);
    vtC.set(82, (void*)&MockF82);
    vtC.set(83, (void*)&MockF83);
    vtC.set(180, (void*)&MockF180);
    g_vtC2 = &vtC2;                                                       // the second child vtable (MockF83 switches the child to it)
    vtC2.set(187, (void*)&MockF187);
    vtC2.set(82, (void*)&MockF82);
    vtC2.set(83, (void*)&MockF83);
    vtC2.set(180, (void*)&MockF180b);
    alignas(16) uint8_t self[0xB0], fac[0x40], res[0x40], child[0xB0];
    g_child = child;
    g_res = res;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(fac, sizeof fac);
    sc.add(res, sizeof res);
    sc.add(child, sizeof child);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, fac, sizeof fac);
        lab::fill(c.rng, res, sizeof res);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(fac, 0, vtFac.slot);
        lab::putp(res, 0, vtRes.slot);
        lab::putp(child, 0, vtC.slot);
        const U a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, fac, a1, a2, a3); },
                  [&] { return h2::impl::ZWinGfxHandler_vf177(self, nullptr, fac, a1, a2, a3); });
    }
}
