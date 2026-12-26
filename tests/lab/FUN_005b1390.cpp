// Differential test: FUN_005b1390 (0x005B1390, __thiscall (CCom* other), RET 4; EAX = other (other + 0x4008 == 0) or 0). `other`'s list member (this+0x4008) has a MockVT with slot 18 (`call [vt+0x48]`, one
// stack argument = &iter, RET 4: 0x005AE270) and slot 20 (`call [vt+0x50]`, one stack argument, RET 4: 0x005AE2D0; entered with EAX = &iter first, then the vtable pointer): NAKED mocks that write all three
// dwords of the 12-byte iterator record (iter[0] = 0 ends the scan), log values (never the stack address) and which EAX identity they were entered with; slot 20 returns one of four record blocks. THIS list
// has a MockVT whose slot 1 (`call [vt+4]`, one stack argument = the copied record, RET 4: 0x005ADEC0) logs its argument. 0x005B07F0 (__thiscall, 2 stack arguments, RET 8, site 0x005B13ED) returns a scripted
// pool offset and logs ECX + both arguments; the copy goes to this[0x4004] + offset, so the whole pool block is compared. other == 0xFFFFBFF8 drives the `jz` path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b1390.cpp"

namespace {
uint8_t* g_rec_1390[4];
uint32_t __cdecl H18_1390(void* ecxIn, uint32_t a) {
    lab::rec(18, ecxIn);
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H20_1390(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    uint32_t vtp; std::memcpy(&vtp, ecxIn, 4);
    lab::rec(20, ecxIn, (uint32_t)(it[0] != 0), (uint32_t)(eaxIn == a) | ((uint32_t)(eaxIn == vtp) << 1));
    return (uint32_t)(uintptr_t)g_rec_1390[lab::ret32() % 4];
}
uint32_t __cdecl H1_1390(void* ecxIn, uint32_t a) {
    lab::rec(1, ecxIn, a);
    return lab::ret32();
}
uint32_t __fastcall M07F0_1390(void* self, void*, uint32_t a, uint32_t b) {      // 0x005B07F0: __thiscall, 2 stack args, RET 8
    lab::rec(0x005B07F0, self, a, b);
    return (lab::ret32() % 64) * 4;
}
__declspec(naked) void M18_1390() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            call H18_1390
                                            add  esp, 8
                                            ret  4 } }
__declspec(naked) void M20_1390() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call H20_1390
                                            add  esp, 12
                                            ret  4 } }
__declspec(naked) void M1_1390() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           call H1_1390
                                           add  esp, 8
                                           ret  4 } }
} // namespace

LAB_TEST(0x005B1390, 176, FUN_005b1390) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B1390;
    lab::CallMocks cm;
    cm.mock(0x005B07F0, (void*)&M07F0_1390);
    cm.sites({0x005B13ED});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4100];
    alignas(16) static uint8_t other[0x4100];
    alignas(16) uint8_t pool[0x200];
    alignas(16) uint8_t recs[4][0x40];
    lab::MockVT vtO, vtS;
    vtO.set(18, (void*)&M18_1390);
    vtO.set(20, (void*)&M20_1390);
    vtS.set(1, (void*)&M1_1390);
    for (int k = 0; k < 4; ++k) g_rec_1390[k] = recs[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    sc.add(pool, sizeof pool);
    for (int k = 0; k < 4; ++k) sc.add(recs[k], sizeof recs[k]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(other, 0x4008, vtO.slot);
        lab::putp(self, 0x4008, vtS.slot);
        lab::putp(self, 0x4004, pool);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, recs[k], sizeof recs[k]);
            lab::put32(recs[k], 0, c.rng.below(17));
            lab::put32(recs[k], 8, c.rng.below(17));
        }
        void* otherp = (c.rng.below(10) == 0) ? (void*)(uintptr_t)0xFFFFBFF8u : (void*)other;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, otherp); }, [&] { return h2::impl::FUN_005b1390(self, nullptr, otherp); });
    }
}
