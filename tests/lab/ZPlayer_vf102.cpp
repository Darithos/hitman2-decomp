// Differential test: ZPlayer_vf102 (0x0045BFF0) against the original code. Mocks: this->vf255 (RET 0), vf216 (RET 8, the two pointers into `this` are logged), vf259 (RET 0, returns a random
// value that the function stores at +0xADA), the direct call 0x00424330 (thiscall, ONE stack argument; returns a mock object or null) at site 0x0045C046, the object's slot 38 (RET 8),
// the direct call 0x004715C0 (thiscall, no stack args) at site 0x0045C069, and the TAIL target vf209 (slot 209, RET 0): a NAKED pass-through that returns its ENTRY EAX unchanged half
// of the time, so the reimplementation only matches when its EAX at the tail call is the vtable pointer, like the original (`mov eax,[esi]`). Two vtables for `this` alternate.
// The counter at +0xB2A is 0 (the full path) about 60% of the time, otherwise random non-zero / 1 / 0xFFFFFFFF / 0xFFFFFFFE (the early exit returns the old counter). g_pSysInterface is the
// SysIf fixture (dword +0x98 is read). EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf102.cpp"

namespace {
uint32_t __cdecl H209(void* self, uint32_t eaxIn) {
    lab::rec(209u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock209() {                                  // __thiscall(this), RET 0
    __asm {
        push eax
        push ecx
        call H209
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0045BFF0, 141, ZPlayer_vf102) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045BFF0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x004715C0, (void*)&lab::MockU32<0x004715C0>::fn);
    cm.sites({0x0045C046, 0x0045C069});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    for (lab::MockVT* v : {&vtA, &vtB}) {
        v->set(255, (void*)&lab::MockU32<255>::fn);
        v->set(216, (void*)&lab::MockU32<216, void*, void*>::fn);
        v->set(259, (void*)&lab::MockU32<259>::fn);
        v->set(209, (void*)&Mock209);
    }
    vtObj.set(38, (void*)&lab::MockU32<38, void*, void*>::fn);
    alignas(16) uint8_t self[0xB40];
    alignas(16) uint8_t objA[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        sys.fill(c.rng);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::g_retPtrs = {objA, nullptr};
        const unsigned m = c.rng.below(10);
        uint32_t n = m < 6 ? 0u : m == 6 ? 1u : m == 7 ? 0xFFFFFFFFu : m == 8 ? 0xFFFFFFFEu : c.rng.u32();
        lab::put32(self, 0xB2A, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf102(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
