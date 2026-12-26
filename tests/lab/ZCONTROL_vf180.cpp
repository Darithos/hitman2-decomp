// Differential test: ZCONTROL_vf180 (0x004BF930) against the original code (the this->0x70 == arg exit returns EAX == arg: the original loads it with mov eax,[esi+0x70] first).
//  * global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf, its +0x98 object is the helper ECX of the direct call 0x00424310 (mocked, logs ECX = helper and the argument = this);
//  * self vtable: slot 170 (returns one of two owner objects, may be equal) and slot 181, a NAKED mock (the real CHM2Button target 0x00534410 can return without writing EAX):
//    it logs (this, arg) and on some calls returns its ENTRY EAX unchanged (= the result of the slot-176 call, which the reimplementation must preload like the original);
//  * owner vtables: slot 176 with four stack dwords (0x200000, ref, arg, 0: the by-value message layout built on the original's stack); the 0x004BE970 mock sometimes swaps
//    the owners' vtable pointers for another table: the original keeps [owner] from BEFORE the constructor calls (EBP), so a version that re-reads it calls the wrong table;
//  * 0x004BE970 (message constructor, __thiscall 1 arg, RET 4) writes only [this] = its argument and returns `this`, like the real one.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZCONTROL_vf180.cpp"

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
uint32_t __cdecl H181(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(181, ecxv, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                                           // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M181() {                                                        // __thiscall(ecx, 1 stack arg), RET 4: H181(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H181
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BF930, 111, ZCONTROL_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BF930;
    lab::MockVT selfVt, ownerVt, altVt;
    selfVt.set(170, (void*)&lab::MockPtr<170>::fn);
    selfVt.set(181, (void*)&M181);
    ownerVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(176, (void*)&lab::MockU32<9176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BF953, 0x004BF965, 0x004BF96E});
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
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: lab::put32(self, 0x70, arg); break;                                // the early exit
            case 1: lab::put32(self, 0x70, arg ^ 1u); break;                           // near miss
            case 2: arg = 0; break;
            default: break;
        }
        switch (c.rng.below(4)) {                                                      // this->0x74 & arg: zero (arg := 1) or not
            case 0: lab::put32(self, 0x74, 0); break;
            case 1: lab::put32(self, 0x74, arg); break;
            case 2: lab::put32(self, 0x74, ~arg); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZCONTROL_vf180(self, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
}
