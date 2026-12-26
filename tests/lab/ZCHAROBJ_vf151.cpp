// Differential test: ZCHAROBJ_vf151 (0x004BB350) against the original code. Global fixture 0x006A8C64 (g_pSysInterface, sysif.h). The direct call 0x004141A0 (ECX = the system
// interface, 1 argument) is mocked; it sometimes swaps the vtable pointer of `this` (the original re-reads [this] AFTER the call for the tail jump). The tail target (slot 133,
// real targets are RET 0) is a NAKED pass-through mock that returns its ENTRY EAX unchanged half of the time: the original's EAX is then the vtable pointer, which the
// reimplementation only returns if it preloads EAX like the original. Two different vtables alternate. this[0x9C] is 0 about a third of the time.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCHAROBJ_vf151.cpp"

namespace {
uint8_t* g_self = nullptr;
void* g_vtA = nullptr;
void* g_vtB = nullptr;
uint32_t g_swap = 0;
uint32_t __fastcall M141A0(void* sysp, void*, uint32_t p) {
    lab::rec(0x4141A0u, sysp, p);
    if (g_swap & 1) lab::putp(g_self, 0, (lab::get32(g_self, 0) == (uint32_t)(uintptr_t)g_vtA) ? g_vtB : g_vtA);
    return lab::ret32();
}
uint32_t __cdecl H(void* self, uint32_t eaxIn) {
    lab::rec(133u, self, lab::get32(self, 0x95) & 0xFFu, lab::get32(self, 0x9C));
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock() {
    __asm {
        push eax
        push ecx
        call H
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BB350, 53, ZCHAROBJ_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004BB350;
    lab::CallMocks cm;
    cm.mock(0x004141A0, (void*)&M141A0);
    cm.sites({0x004BB36B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(133, (void*)&Mock);
    vtB.set(133, (void*)&Mock);
    g_vtA = vtA.slot;
    g_vtB = vtB.slot;
    alignas(16) uint8_t self[0xC0];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x9C, 0);
        g_swap = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCHAROBJ_vf151(self, nullptr); });
    }
}
