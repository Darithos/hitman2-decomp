// Differential test: FUN_00408660 (0x00408660) against the original code. 0x00409150 is mocked as __stdcall (RET 4, ECX ignored: it writes ECX first), logging its argument (the address 0x00681228)
// and returning the address of a test block whose first dword is random (the table entry); the null result crashes the original (page 0) and is not driven.
// 0x004086A0 is mocked as __thiscall RET 4: it logs ECX and the argument and REWRITES this->4 with a random value, so a stale (not re-read) this->4 shows up as a different second argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00408660.cpp"

namespace {
uint8_t* g_ent = nullptr;
uint32_t __stdcall M409150(uint32_t a) {
    lab::rec(0x00409150, nullptr, a);
    return (uint32_t)(uintptr_t)g_ent;
}
uint32_t __fastcall M4086A0(void* self, void*, uint32_t a) {
    lab::rec(0x004086A0, self, a);
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
}

LAB_TEST(0x00408660, 55, FUN_00408660) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00408660;
    lab::CallMocks cm;
    cm.mock(0x00409150, (void*)&M409150);
    cm.mock(0x004086A0, (void*)&M4086A0);
    cm.sites({0x00408669, 0x0040867D, 0x0040868F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], ent[0x20];
    g_ent = ent;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ent, sizeof ent);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ent, sizeof ent);
        if (c.rng.below(4) == 0) lab::put32(ent, 0, c.rng.below(40));                 // small realistic indices too
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00408660(self, nullptr); });
    }
}
