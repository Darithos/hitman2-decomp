// Differential test: ZWINOBJSPRITEHOLDER_vf056 (0x005ADFC0) against the original code (the engine's malloc(this->0x10 * 4 + 0x10)).
//  * the allocator-pointer global 0x006A8C58 (reached through the .rdata constant 0x006643CC) is declared as a pointer fixture (a mock allocator block with a MockVT), null a third
//    of the time (the CRT-malloc fallback); this->0x10 is random (large values wrap the 32-bit size and exercise the `and eax,0x1FFFFFFF` of the fallback);
//  * slot 1 (+4) of the allocator is a NAKED RET 4 pass-through: it logs ECX (= the allocator), EDX (= its vtable), the stack argument and its ENTRY EAX (= the size) and returns the
//    entry EAX unchanged half of the time, the full EAX is compared; two allocator vtables alternate;
//  * the CRT malloc 0x005A0D7B (__cdecl, one stack argument; call site 0x005ADFE3) is a NAKED __cdecl pass-through logging ECX, the argument and its entry EAX, returning the entry EAX
//    half of the time and a random value otherwise.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf056.cpp"

namespace {
uint32_t __cdecl H1(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(1u, ecxv, edxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H1
        add  esp, 16
        ret  4
    }
}
uint32_t __cdecl HMalloc(void* ecxv, uint32_t eaxIn, uint32_t n) {
    lab::rec(0x005A0D7B, ecxv, n, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MMalloc() {          // __cdecl, one stack argument at [esp+4], EAX = entry EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HMalloc
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005ADFC0, 44, ZWINOBJSPRITEHOLDER_vf056) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005ADFC0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005ADFE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(1, (void*)&Mock1);
    vtB.set(1, (void*)&Mock1);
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
        if (c.rng.below(3) == 0) lab::put32(self, 0x10, c.rng.below(64));          // ordinary counts as well as huge/wrapping ones
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf056(self, nullptr); });
    }
}
