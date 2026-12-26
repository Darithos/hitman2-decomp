// Differential test: FUN_005b1440 (0x005B1440, __thiscall (name, n1, tag, n2, data), RET 0x14; EAX = the result of the list add call). The object has a MockVT with slot 40 (`call [vt+0xA0]`, 2 stack arguments
// (name, 0), RET 8: 0x005B1640) and its list member (this+0x4008) a MockVT with slot 1 (`call [vt+4]`, one stack argument = the new record, RET 4: 0x005ADEC0, entered with EAX = the record pointer): a NAKED
// pass-through that logs the argument and whether its entry EAX equals it, and returns its entry EAX / only AL replaced / random. 0x005B07F0 (__thiscall, 2 stack arguments, RET 8, site 0x005B146D) returns a
// scripted pool offset and logs ECX + both arguments. The whole pool block is compared (header, copied name and payload, tag / sizes). n1 and n2 cover all residues mod 4.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1440.cpp"

namespace {
uint32_t __cdecl H1_1440(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(1, ecxIn, a, (uint32_t)(eaxIn == a));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M1_1440() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call H1_1440
                                           add  esp, 12
                                           ret  4 } }
uint32_t __fastcall M07F0_1440(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B07F0, self, a, b);
    return (lab::ret32() % 32) * 4;
}
} // namespace

LAB_TEST(0x005B1440, 140, FUN_005b1440) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t, uint32_t, uint32_t, const void*);
    const Fn original = (Fn)0x005B1440;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&M07F0_1440);
    cm.sites({0x005B146D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4100];
    alignas(16) uint8_t pool[0x400];
    alignas(16) uint8_t nm[0x40];
    alignas(16) uint8_t dt[0x40];
    lab::MockVT vtSelf, vtList;
    vtSelf.set(40, (void*)&lab::MockU32<40, const void*, uint32_t>::fn);
    vtList.set(1, (void*)&M1_1440);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(nm, sizeof nm);
    sc.add(dt, sizeof dt);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, nm, sizeof nm);
        lab::fill(c.rng, dt, sizeof dt);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x4008, vtList.slot);
        lab::putp(self, 0x4004, pool);
        const uint32_t n1 = c.rng.below(0x21), n2 = c.rng.below(0x21), tag = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nm, n1, tag, n2, dt); }, [&] { return h2::impl::FUN_005b1440(self, nullptr, nm, n1, tag, n2, dt); });
    }
}
