// Differential test: ZBUTTON_vf184 (0x004BEC10) against the original code. The original is entered through lab::EaxThunk (a random caller EAX K): the this->0x70 == 0x20 exit must
// return K, every other path the result of the last virtual call (owner.vf204, scripted 32-bit EAX).
//  * self vtable: slot 180 (logs the argument 2) and slot 170 (returns one of two owner objects, chosen by the scripted RNG, so the owners may be the same or different);
//  * owner vtables: slot 180 (logged with a distinct tag + `this` + the argument = the button) and slot 204 (5 stack dwords: 0x10 and the 16-byte message by value);
//  * direct call 0x004BE970 (the message constructor, __thiscall, 1 stack arg, RET 4) is mocked: it logs its argument and the three message dwords the caller pushed by VALUE
//    (the message lives on the stack, so its address cannot be compared) and writes only msg[0] with a scripted value, exactly like the real one writes only [this];
//  * that mock also, sometimes, swaps the vtable pointer of the owner objects for another table (slot 204 logged with another tag): the original read the vtable of the second owner
//    BEFORE this call (EBX), so a version that re-reads it afterwards calls the wrong table and the log differs.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/ZBUTTON_vf184.cpp"

namespace {
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
void* g_altSlots = nullptr;

uint32_t __fastcall M4BE970(void* msg, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    for (int k = 1; k < 4; ++k) lab::g_env.log.push_back(lab::get32(msg, k * 4));       // the dwords the caller pushed (msg[0] is the junk ECX it pushed first)
    lab::put32(msg, 0, lab::ret32());                                                    // the real constructor writes just this one dword
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_objA, 0, g_altSlots);
    if (r & 2) lab::putp(g_objB, 0, g_altSlots);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg));                      // mov eax,ecx
}
uint32_t __fastcall OwnerSlot180(void* self, void*, void* arg) {
    lab::rec(1180, self, arg);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BEC10, 99, ZBUTTON_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BEC10);
    const Fn original = th.as<Fn>();
    lab::MockVT selfVt, ownerVt, altVt;
    selfVt.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);
    selfVt.set(170, (void*)&lab::MockPtr<170>::fn);
    ownerVt.set(180, (void*)&OwnerSlot180);
    ownerVt.set(204, (void*)&lab::MockU32<204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(180, (void*)&OwnerSlot180);
    altVt.set(204, (void*)&lab::MockU32<9204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BEC5E});                                                           // the `call 0x004be970` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    g_objA = objA;
    g_objB = objB;
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(objA);
    lab::g_retPtrs.push_back(objB);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(objA, 0, ownerVt.slot);
        lab::putp(objB, 0, ownerVt.slot);
        if (c.rng.below(4) == 0) lab::put32(self, 0x70, 0x20);                        // the early exit
        else if (c.rng.below(8) == 0) lab::put32(self, 0x70, 0x21);                   // near miss
        switch (c.rng.below(3)) { case 0: lab::put32(self, 0xA4, 1); break; case 1: lab::put32(self, 0xA4, 0); break; default: break; }
        const uint32_t k = c.rng.u32();                                               // the caller's EAX on entry
        th.set(k);
        const uint32_t unusedArg = c.rng.u32();                                       // the one stack dword the RET 4 pops; the body never reads it
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, unusedArg); }, [&] { return h2::impl::ZBUTTON_vf184(self, k, unusedArg); });
    }
    lab::g_retPtrs.clear();
}
