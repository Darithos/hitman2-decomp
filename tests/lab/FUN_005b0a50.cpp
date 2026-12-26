// Differential test: FUN_005b0a50 (0x005B0A50, __thiscall (a1, src, a3), RET 0xC; EAX = the result of 0x005B0F80). The source list object `src` has a MockVT with slot 5 (`call [vt+0x14]`, no stack argument, returns
// the element count 0..3), slot 18 (`call [vt+0x48]`, one stack argument = &iter, RET 4) and slot 20 (`call [vt+0x50]`, one stack argument, RET 4; entered with EAX = &iter): NAKED mocks that write all three dwords
// of the 12-byte iterator record (iter[0] = 0 ends the scan after at most 3 elements), log values only and which EAX identity slot 20 was entered with, and slot 20 returns one of four fake element pointers.
// 0x005B0F80 (__thiscall, 5 stack arguments (a1, 4, a3, buf, 0), RET 20, site 0x005B0ACA, entered with EAX = the last slot-20 result) is mocked by a NAKED pass-through that logs ECX, the arguments by value (the
// buffer is a stack array: its header dword and the elements actually stored are logged as values) and its entry EAX, and returns the entry EAX / only AL replaced / random. 0x005A1750 (alloca probe) runs for real.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0a50.cpp"

namespace {
int g_calls20_0a50 = 0, g_nz_0a50 = 0;
uint32_t g_fake_0a50[4] = {0x11112220u, 0x22223330u, 0x33334440u, 0x44445550u};
uint32_t __cdecl H5_0a50(void* ecxIn) {
    lab::rec(5, ecxIn);
    return lab::ret32() % 4;
}
uint32_t __cdecl H18_0a50(void* ecxIn, uint32_t a) {
    lab::rec(18, ecxIn);
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H20_0a50(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    uint32_t* it = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(a));
    const bool nz = (g_calls20_0a50++ < 4) && (lab::ret32() % 4 != 0) && g_nz_0a50 < 3;
    it[0] = nz ? (lab::ret32() | 1u) : 0u; it[1] = lab::ret32(); it[2] = lab::ret32();
    if (nz) ++g_nz_0a50;
    lab::rec(20, ecxIn, (uint32_t)nz, (uint32_t)(eaxIn == a));
    return g_fake_0a50[lab::ret32() % 4];
}
uint32_t __cdecl HF80_0a50(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t buf, uint32_t a5) {
    lab::rec(0x005B0F80, ecxIn, a1, a2, a3, a5, eaxIn);
    const uint32_t* b = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(buf));
    lab::g_env.log.push_back(b[0]);
    for (int i = 0; i < g_nz_0a50; ++i) lab::g_env.log.push_back(b[1 + i]);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M5_0a50() { __asm { push ecx
                                          call H5_0a50
                                          add  esp, 4
                                          ret } }
__declspec(naked) void M18_0a50() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            call H18_0a50
                                            add  esp, 8
                                            ret  4 } }
__declspec(naked) void M20_0a50() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call H20_0a50
                                            add  esp, 12
                                            ret  4 } }
__declspec(naked) void MF80_0a50() {      // __thiscall, 5 stack args (a1, a2, a3, buf, a5), RET 20, entry EAX
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push ecx
        push eax
        call HF80_0a50
        add  esp, 28
        ret  20
    }
}
} // namespace

LAB_TEST(0x005B0A50, 139, FUN_005b0a50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*, uint32_t);
    const Fn original = (Fn)0x005B0A50;
    lab::CallMocks cm;
    cm.mock(0x005B0F80, (void*)&MF80_0a50);
    cm.sites({0x005B0ACA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t src[0x20];
    lab::MockVT vt;
    vt.set(5, (void*)&M5_0a50);
    vt.set(18, (void*)&M18_0a50);
    vt.set(20, (void*)&M20_0a50);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::putp(src, 0, vt.slot);
        const uint32_t a1 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_calls20_0a50 = 0; g_nz_0a50 = 0; return original(self, a1, src, a3); },
                  [&] { g_calls20_0a50 = 0; g_nz_0a50 = 0; return h2::impl::FUN_005b0a50(self, nullptr, a1, src, a3); });
    }
}
