// Differential test: FUN_005e3940 (0x005E3940, __thiscall (this unused, a0 unused, a1, a2), RET 0xC). Direct callees (mocked at their call sites): 0x005E4DC0 (singleton accessor, __cdecl no argument:
// the original's `push esi` before it is the stack argument of the next call, which pops it) returning `inst`; 0x005E5500 (__thiscall, ONE stack argument, RET 4; logs ECX and a1) returning a record
// pointer or null. The record's dword +0x1C is the callback object whose vf0 (call [[cb]+0], two stack arguments, RET 8) is a NAKED EAX pass-through mock: it logs ECX, its entry EAX (= the vtable
// pointer), EDX (= a2) and both arguments, and returns its entry EAX unchanged / only AL replaced / random: the full EAX is compared (a missing preload in the reimplementation shows in the log).
// A null record gives EAX = 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e3940.cpp"

namespace {
uint8_t* g_inst = nullptr;
uint32_t __cdecl M4DC0() {
    lab::rec(0x005E4DC0, nullptr);
    return (uint32_t)(uintptr_t)g_inst;
}
uint32_t __cdecl H0(void* ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a1, uint32_t a2) {
    lab::rec(0, ecxv, eaxIn, edxIn, a1, a2);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M0() {
    __asm {
        push dword ptr [esp + 8]        // a2
        push dword ptr [esp + 8]        // a1
        push edx
        push eax
        push ecx
        call H0
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x005E3940, 45, FUN_005e3940) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005E3940;
    lab::CallMocks cm;
    cm.mock(0x005E4DC0, (void*)&M4DC0);
    cm.mock(0x005E5500, (void*)&lab::MockPtr<0x005E5500, uint32_t>::fn);
    cm.sites({0x005E3946, 0x005E394D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT cbvt;
    cbvt.set(0, (void*)&M0);
    alignas(16) uint8_t inst[0x20], rec[0x30], cb[0x20];
    g_inst = inst;
    lab::g_retPtrs = {nullptr, rec, rec};
    lab::Scene sc;
    sc.add(inst, sizeof inst);
    sc.add(rec, sizeof rec);
    sc.add(cb, sizeof cb);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, inst, sizeof inst);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, cb, sizeof cb);
        lab::putp(rec, 0x1C, cb);
        lab::putp(cb, 0, cbvt.slot);
        void* const ecxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecxv, a0, a1, a2); }, [&] { return h2::impl::FUN_005e3940(ecxv, nullptr, a0, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
