// Differential test: FUN_0054ff10 (0x0054FF10), __thiscall, no stack argument, plain RET. 0x005444A0 (site 0x0054FF34, thiscall RET 4) is mocked with MockPtr (returns one of three mock objects);
// their vtable slot 209 (0x344/4, two stack arguments, RET 8) is a NAKED pass-through mock that logs ECX / the entry EAX / both arguments and returns the entry EAX, a partial EAX or a random one
// (callee-EAX rule: a missing preload thunk shows). The mask [this+0x9C] is random, all-ones and zero in some cases (bit 12 decides what EAX is).
//   LIMIT: the receiver class of slot 209 is unknown (RET 8 from the two pushes); the real 0x005444A0 never runs.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054ff10.cpp"

namespace {
uint32_t __cdecl H209(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(209, ecxv, eaxIn, a, b);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M209() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H209
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x0054FF10, 69, FUN_0054ff10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054FF10;
    lab::MockVT vt;
    vt.set(209, (void*)&M209);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objs[3][0x20];
    lab::g_retPtrs.clear();
    for (auto& o : objs) { lab::g_retPtrs.push_back(o); }
    lab::CallMocks cm;
    cm.mock(0x005444A0, (void*)&lab::MockPtr<0x005444A0, uint32_t>::fn);
    cm.site(0x0054FF34);
    if (!cm.ok()) { c.fail("callmock setup"); return; }
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vt.slot); }
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0x9C, 0xFFFFFFFFu); break;
            case 1: lab::put32(self, 0x9C, 0); break;
            case 2: lab::put32(self, 0x9C, lab::get32(self, 0x9C) | 0x1000u); break;
            case 3: lab::put32(self, 0x9C, lab::get32(self, 0x9C) & ~0x1000u); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054ff10(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
