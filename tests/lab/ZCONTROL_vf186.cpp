// Differential test: ZCONTROL_vf186 (0x004BFB60) against the original code (entered through lab::EaxThunk: the this->0x70 == 0x20 exit returns the caller's EAX).
//  * global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf, its +0x98 object is the helper ECX of the direct call 0x00424330 (mocked, logs ECX and the argument);
//  * self vtable: slot 170 (returns one of two owner objects, may be equal) and slot 188 (scripted value);
//  * owner vtables: slot 176 with four stack dwords (1, v, 0, geom: the by-value message layout built on the original's stack); the 0x004BE970 mock sometimes swaps the
//    owners' vtable pointers for another table: the original keeps [owner] from BEFORE the constructor calls (EBX), so a version that re-reads it calls the wrong table;
//  * 0x004BE970 (message constructor, __thiscall 1 arg, RET 4) writes only [this] = its argument and returns `this`, like the real one.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/ui/ZCONTROL_vf186.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
void* g_altSlots = nullptr;

uint32_t __fastcall M4BE970(void* msg, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    lab::put32(msg, 0, a);                                                             // the real constructor writes just this one dword
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_objA, 0, g_altSlots);
    if (r & 2) lab::putp(g_objB, 0, g_altSlots);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg));                    // mov eax,ecx
}
} // namespace

LAB_TEST(0x004BFB60, 88, ZCONTROL_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BFB60);
    const Fn original = th.as<Fn>();
    lab::MockVT selfVt, ownerVt, altVt;
    selfVt.set(170, (void*)&lab::MockPtr<170>::fn);
    selfVt.set(188, (void*)&lab::MockU32<188>::fn);
    ownerVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(176, (void*)&lab::MockU32<9176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BFB87, 0x004BFB92, 0x004BFBA5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    g_objA = objA;
    g_objB = objB;
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(objA);
    lab::g_retPtrs.push_back(objB);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(objA, 0, ownerVt.slot);
        lab::putp(objB, 0, ownerVt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x70, 0x20);                         // the early exit
        else if (c.rng.below(8) == 0) lab::put32(self, 0x70, 0x21);                    // near miss
        const uint32_t k = c.rng.u32();                                                // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZCONTROL_vf186(self, k); });
    }
    lab::g_retPtrs.clear();
}
