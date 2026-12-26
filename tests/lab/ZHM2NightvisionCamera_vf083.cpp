// Differential test: ZHM2NightvisionCamera_vf083 (0x004EEFD0) against the original code. Lab v2:
//   vtable slot 136 (`call [eax+0x220]`): 1 stack arg = the address of the original's 16-byte stack local. The mock logs the four dwords BY VALUE (the address differs between the two runs)
//               and scribbles the whole 16 bytes afterwards (the callee may write the whole frame region).
//   vtable slot 155 (`call [edx+0x26C]`): 1 stack arg (the dword read from this+0x19B). The mock scribbles this+0x2C and this+0x19B, so a store or a load in the wrong order shows up.
//   direct call 0x004EEDB0: __thiscall, 1 stack arg (the constant 1), RET 4, random full EAX: it is the result of the function, compared in full.
// The vtable pointer is re-read after the slot-136 call in the original; the slot-136 mock also switches the vtable pointer of the object (dword 0) to the other one of two mock tables
// with different slot-155 mocks, so a vtable pointer read only once at entry would call the wrong table.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf083.cpp"

namespace {
lab::MockVT* g_vt[2] = {nullptr, nullptr};                       // the two vtables; the slot-136 mock may switch the object to the other one
uint32_t __fastcall M136(void* self, void*, uint32_t* rc) {
    lab::rec(136, self);
    for (int k = 0; k < 4; ++k) lab::g_env.log.push_back(rc[k]);
    for (int k = 0; k < 4; ++k) rc[k] = lab::ret32();
    if (lab::ret32() & 1) lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)g_vt[0]->slot) ? g_vt[1]->slot : g_vt[0]->slot);
    return lab::ret32();
}
uint32_t __fastcall M155a(void* self, void*, uint32_t a) {
    lab::rec(155, self, a);
    lab::g_env.log.push_back(lab::get32(self, 0x2C));            // = 5 at the call
    lab::put32(self, 0x2C, lab::ret32());
    lab::put32(self, 0x19B, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M155b(void* self, void*, uint32_t a) {       // a different table: a distinguishable log id
    lab::rec(1155, self, a);
    lab::g_env.log.push_back(lab::get32(self, 0x2C));
    lab::put32(self, 0x2C, lab::ret32());
    lab::put32(self, 0x19B, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004EEFD0, 91, ZHM2NightvisionCamera_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EEFD0;
    lab::MockVT vtA, vtB;
    g_vt[0] = &vtA;
    g_vt[1] = &vtB;
    vtA.set(136, (void*)&M136);
    vtA.set(155, (void*)&M155a);
    vtB.set(136, (void*)&M136);
    vtB.set(155, (void*)&M155b);
    lab::CallMocks cm;
    cm.mock(0x004EEDB0, (void*)&lab::MockU32<0x004EEDB0, uint32_t>::fn);
    cm.sites({0x004EF021});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (c.rng.u32() & 1) ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf083(self, nullptr); });
    }
}
