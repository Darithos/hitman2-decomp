// Differential test: FUN_005dc740 (0x005DC740, __thiscall, no stack argument, plain RET) against the original code. operator_new 0x005D4FD0 (site 0x005DC746, __cdecl, one argument; it
// loads ECX itself before reading it, so the mock is __cdecl) logs its size and returns one of three 0x20-byte heap blocks (random bytes; never null: the original then faults on page 0,
// cov_waiver for `xor esi,esi`). 0x005E5710 (site 0x005DC76E, __thiscall, no argument) returns a random size; 0x005E55F0 (site 0x005DC782, __thiscall, one argument) logs ECX and the
// new object. The new object's vtable 0x00648118 is the REAL one the function stores: its slot 3 (+0xC, real target 0x005DE5E0, RET 4) is pointed at a mock for the test and restored
// afterwards. Full EAX (the new object), the call log and the post-state (object, heap blocks) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005dc740.cpp"

namespace {
uint32_t __cdecl dc74_New(uint32_t n) {
    lab::rec(0x005D4FD0u, nullptr, n);
    return (uint32_t)(uintptr_t)lab::retPtr();
}
void dc74_SetSlot(uint32_t at, uint32_t v) {
    DWORD old;
    VirtualProtect(reinterpret_cast<void*>(at), 4, PAGE_READWRITE, &old);
    std::memcpy(reinterpret_cast<void*>(at), &v, 4);
    VirtualProtect(reinterpret_cast<void*>(at), 4, old, &old);
}
} // namespace

LAB_TEST(0x005DC740, 76, FUN_005dc740) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DC740;
    lab::CallMocks cm;
    cm.mock(0x005D4FD0, (void*)&dc74_New);
    cm.mock(0x005E5710, (void*)&lab::MockU32<0x005E5710>::fn);
    cm.mock(0x005E55F0, (void*)&lab::MockU32<0x005E55F0, uint32_t>::fn);
    cm.sites({0x005DC746, 0x005DC76E, 0x005DC782});
    if (!cm.ok()) c.fail("call mock setup failed");
    const uint32_t slot3 = lab::get32(reinterpret_cast<void*>(0x00648118), 0xC);
    dc74_SetSlot(0x00648118 + 0xC, (uint32_t)(uintptr_t)&lab::MockU32<3, uint32_t>::fn);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t heap[3][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 3; ++k) { sc.add(heap[k], 0x20); lab::g_retPtrs.push_back(heap[k]); }
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int k = 0; k < 3; ++k) lab::fill(c.rng, heap[k], 0x20);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dc740(self, nullptr); });
    }
    lab::g_retPtrs.clear();
    dc74_SetSlot(0x00648118 + 0xC, slot3);
}
