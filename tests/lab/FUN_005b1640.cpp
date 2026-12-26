// Differential test: FUN_005b1640 (0x005B1640, __thiscall (name, len), RET 8; EAX = (slot-17 result & ~0xFF) | 1 / 0 / entry EAX with AL cleared; the original is entered through lab::EaxThunk). The list member object at this+0x4008 gets a MockVT: slot 18 (`call [vt+0x48]`, one stack argument =
// &iter, RET 4: read from 0x005AE270) and slot 20 (`call [vt+0x50]`, one stack argument = &iter, RET 4: read from 0x005AE2D0; entered with EAX = &iter). Both are NAKED mocks: they write all three dwords of
// the 12-byte iterator record (iter[0] = 0 ends the scan), log only values (never the stack address) and, for slot 20, whether the entry EAX equals the argument (callee-EAX preload check); slot 20 returns a
// record from the test's record blocks. 0x00619100 (__cdecl, 3 stack args, site 0x005B169E, 0x005B16E2; resolved as a cdecl compare: the caller `add esp,0xC`) is mocked, 0 = equal about a third of the time. The
// `this + 0x4008 == 0` path (jz 0x005B180C) is driven with this = 0xFFFFBFF8.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b1640.cpp"

namespace {
uint8_t* g_rec_1640[4];
uint32_t __cdecl H18_1640(void* ecxIn, uint32_t a) {
    lab::rec(18, ecxIn);
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H20_1640(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = (lab::ret32() % 4 == 0) ? 0u : (lab::ret32() | 1u); it[1] = lab::ret32(); it[2] = lab::ret32();
    uint32_t vtp; std::memcpy(&vtp, ecxIn, 4);
    lab::rec(20, ecxIn, (uint32_t)(it[0] != 0), (uint32_t)(eaxIn == a) | ((uint32_t)(eaxIn == vtp) << 1));
    return (uint32_t)(uintptr_t)(g_rec_1640[lab::ret32() % 4] + 8);
}
uint32_t __cdecl H17_1640(uint32_t eaxIn, void* ecxIn, uint32_t a) {   // slot 17 (`call [vt+0x44]`): entered with EAX = the vtable pointer; pass-through / AL only / random
    uint32_t vtp; std::memcpy(&vtp, ecxIn, 4);
    lab::rec(17, ecxIn, (uint32_t)(eaxIn == vtp));
    (void)a;
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl M619100_1640(const void* a, const void* b, uint32_t n) {
    lab::rec(0x00619100, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
__declspec(naked) void M17_1640() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call H17_1640
                                            add  esp, 12
                                            ret  4 } }
__declspec(naked) void M18_1640() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            call H18_1640
                                            add  esp, 8
                                            ret  4 } }
__declspec(naked) void M20_1640() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call H20_1640
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x005B1640, 191, FUN_005b1640) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    lab::EaxThunk th(0x005B1640);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&M619100_1640);
    cm.mock(0x005B06D0, (void*)&lab::MockU32<0x005B06D0, uint32_t, uint32_t>::fn);
    cm.sites({0x005B169E, 0x005B16E2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x4100];
    alignas(16) uint8_t recs[4][0x40];
    alignas(16) char name[24];
    lab::MockVT vt;
    vt.set(17, (void*)&M17_1640);
    vt.set(18, (void*)&M18_1640);
    vt.set(20, (void*)&M20_1640);
    for (int k = 0; k < 4; ++k) g_rec_1640[k] = recs[k];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int k = 0; k < 4; ++k) sc.add(recs[k], sizeof recs[k]);
    sc.add(name, sizeof name);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0x4008, vt.slot);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, recs[k], sizeof recs[k]);
        const uint32_t nl = c.rng.below(8);
        for (uint32_t k = 0; k < nl; ++k) name[k] = (char)(1 + c.rng.below(200));
        name[nl] = 0;
        const uint32_t argLen = c.rng.below(3) == 0 ? 0u : (c.rng.below(2) ? nl + 1 : c.rng.below(10));
        const uint32_t effLen = argLen == 0 ? nl + 1 : argLen;
        for (int k = 0; k < 4; ++k) lab::put32(recs[k] + 8, 0, c.rng.below(3) == 0 ? c.rng.below(10) : effLen);
        void* thisp = (c.rng.below(10) == 0) ? (void*)(uintptr_t)0xFFFFBFF8u : (void*)self;
        const uint32_t kEax = c.rng.u32();
        th.set(kEax);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisp, name, argLen); }, [&] { return h2::impl::FUN_005b1640(thisp, kEax, name, argLen); });
    }
}
