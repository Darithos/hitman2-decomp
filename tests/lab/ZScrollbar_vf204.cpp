// Differential test: ZScrollbar_vf204 (0x004C0040) against the original code. EAX is compared in full.
//
//  * slot 170 of this (the window-root getter, no args): MockPtr, returns one of two scratch objects (re-read from the vtable on each of its up to three uses).
//  * slot 187 of the root (one pointer arg, result ignored), slot 205 (THREE dwords: 2, 0, this) and slot 204 (FIVE dwords: 2, 0, this, 0, 1) of the root: NAKED EAX pass-through stubs, so the
//    full-EAX comparison fails unless the reimplementation preloads EAX like the original (EAX = the 0x004BE970 result).
//  * 0x004BE970 (__thiscall, one stack arg, plain RET 4: stores the arg at [ecx] and returns ecx; the real one returns the ADDRESS OF THE 8-BYTE RECORD ON THE CALLER'S STACK): the mock does the
//    same store, logs the arg and the record's second dword by value (the record address itself is not comparable) and returns a scripted EAX.
// AL is forced to 1 by the original on both success paths and cleared on the mismatch path, so bits 8..31 (arg bits on mismatch, the callee's EAX otherwise) are what the test is really about.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_vf204.cpp"

namespace {
uint32_t EaxMockBody(uint32_t slot, uint32_t nargs, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(slot);
    lab::g_env.log.push_back(lab::u32Of(self));
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
}
#define EAX_NAKED(NAME, RETBYTES)                                                                                                       \
    namespace {                                                                                                                         \
    __declspec(naked) void NAME() {                                                                                                     \
        __asm lea edx, [esp + 4]                                                                                                        \
        __asm push edx                                                                                                                  \
        __asm push eax                                                                                                                  \
        __asm push ecx                                                                                                                  \
        __asm call NAME##_H                                                                                                             \
        __asm add esp, 12                                                                                                               \
        __asm ret RETBYTES                                                                                                              \
    }                                                                                                                                   \
    }
#define EAX_MOCK(NAME, SLOT, NARGS, RETBYTES)                                                                                           \
    namespace {                                                                                                                         \
    uint32_t __cdecl NAME##_H(void* self, uint32_t eaxIn, const uint32_t* a) { return EaxMockBody(SLOT, NARGS, self, eaxIn, a); }      \
    }                                                                                                                                   \
    EAX_NAKED(NAME, RETBYTES)

EAX_MOCK(M187, 187, 1, 4)
EAX_MOCK(M205, 205, 3, 12)
EAX_MOCK(M204, 204, 5, 20)

namespace {
// slot 170 of this: returns one of the scratch objects; logs the dword at +0xC8 (the byte store `this[0xC8] = 1` sits BETWEEN the second and the third slot-170 call)
void* __fastcall M170(void* self, void*) {
    lab::rec(170, self, lab::get32(self, 0xC8));
    return lab::retPtr();
}
uint32_t __fastcall M4BE970(void* rec, void*, uint32_t arg) {
    lab::rec(0x004BE970, nullptr, arg, lab::get32(rec, 4));               // the second dword of the record (= this) by value
    lab::put32(rec, 0, arg);                                              // like the real one
    return lab::ret32();                                                  // the real one returns ECX (a stack address): here a scripted value
}
} // namespace

LAB_TEST(0x004C0040, 167, ZScrollbar_vf204) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C0040;
    lab::MockVT vt, vtO;
    vt.set(170, (void*)&M170);
    vtO.set(187, (void*)&M187);
    vtO.set(205, (void*)&M205);
    vtO.set(204, (void*)&M204);
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004C0084, 0x004C00B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0], o1[0x40], o2[0x40];
    lab::g_retPtrs = {o1, o2};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::putp(self, 0, vt.slot);
        lab::putp(o1, 0, vtO.slot);
        lab::putp(o2, 0, vtO.slot);
        const uint32_t handle = c.rng.u32();
        lab::put32(self, 0xB0, handle);
        const uint32_t a1 = (c.rng.below(3) == 0) ? c.rng.u32() : handle;       // mostly the matching handle
        const uint32_t a2 = (c.rng.below(3) == 0) ? c.rng.u32() : (c.rng.below(2) ? 2u : c.rng.below(5));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZScrollbar_vf204(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
