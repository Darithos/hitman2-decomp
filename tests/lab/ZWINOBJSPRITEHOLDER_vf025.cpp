// Differential test: ZWINOBJSPRITEHOLDER_vf025 (0x005AE630) against the original code (free a node unless it is the embedded node at this+0x1C).
//  * p is the embedded node (this+0x1C) a quarter of the time: the original returns p without calling anything;
//  * the allocator-pointer global 0x006A8C58 (reached through the .rdata constant 0x006643CC) is declared as a pointer fixture (a mock allocator block with a MockVT), null a third of
//    the time (the CRT-free fallback);
//  * slot 3 (+0xC) of the allocator is a NAKED RET 4 pass-through: it logs ECX (= the allocator), EDX (= its vtable), the stack argument and its ENTRY EAX (= p) and returns the entry EAX
//    unchanged half of the time, the full EAX is compared; two allocator vtables alternate;
//  * the CRT free 0x005A0D12 (__cdecl, one stack argument; call site 0x005AE651) is a NAKED __cdecl pass-through logging ECX (= 0), the argument and its entry EAX (= p), returning the
//    entry EAX, (entry EAX & 0xFFFFFF00) | 0x5A or a random value. p is zero now and then (the real function returns without writing EAX for null).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf025.cpp"

namespace {
uint32_t __cdecl H3(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(3u, ecxv, edxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock3() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H3
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl HFree(void* ecxv, uint32_t eaxIn, uint32_t p) {
    lab::rec(0x005A0D12, ecxv, p, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | 0x5Au;
        default: return lab::ret32();
    }
}
__declspec(naked) void MFree() {            // __cdecl, one stack argument at [esp+4], EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HFree
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005AE630, 42, ZWINOBJSPRITEHOLDER_vf025) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AE630;
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005AE651});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(3, (void*)&Mock3);
    vtB.set(3, (void*)&Mock3);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        uint32_t p = c.rng.u32();
        switch (c.rng.below(8)) {
            case 0: case 1: p = (uint32_t)(uintptr_t)self + 0x1C; break;          // the embedded node: nothing is freed, EAX = p
            case 2: p = 0; break;
            case 3: p = (uint32_t)(uintptr_t)self + 0x1C + (c.rng.below(2) ? 4u : (uint32_t)-4); break;   // close to the embedded node but not equal
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf025(self, nullptr, p); });
    }
}
