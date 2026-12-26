// Differential test: ZWINOBJSPRITEHOLDER_vf014 (0x005AE4B0) against the original code (allocate a text buffer, _itoa the node values into it, free it).
//  * the allocator-pointer global 0x006A8C58 (through the .rdata constant 0x006643CC) is a pointer fixture, null a third of the time (cdecl malloc 0x005A0D7B / CRT free 0x005A0D12);
//  * the list at this->0x04 has 0..3 nodes (next at +4, count at +8, values at +0x10 + k*stride*4, stride = this->0x18 in 0..3), the counts include 0;
//  * _itoa (0x006192A9, cdecl, 3 args) is mocked: it logs (value, dest, radix) and writes a scripted 1..6 character string + NUL at dest, so the strlen advance and the
//    `byte [esi-1] = 0` store show up in the post-state of the buffer;
//  * the free call is a NAKED pass-through (slot 3: __thiscall RET 4, and the CRT free: __cdecl) that logs ECX/EDX/argument/entry EAX and returns the entry EAX unchanged half
//    of the time (the entry EAX = buf is compared in full).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf014.cpp"

namespace {
uint8_t* g_buf = nullptr;
uint32_t __cdecl HAlloc(void* ecxv, uint32_t n) {
    lab::rec(0xA1u, ecxv, n);
    return (uint32_t)(uintptr_t)g_buf;
}
__declspec(naked) void MAlloc() {           // allocator slot 1: __thiscall, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        call HAlloc
        add  esp, 8
        ret  4
    }
}
uint32_t __cdecl HMalloc(uint32_t n) {
    lab::rec(0x005A0D7B, nullptr, n);
    return (uint32_t)(uintptr_t)g_buf;
}
__declspec(naked) void MMalloc() {
    __asm {
        push dword ptr [esp + 4]
        call HMalloc
        add  esp, 4
        ret
    }
}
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
char* __cdecl MItoa(int v, char* d, int radix) {
    lab::rec(0x006192A9, nullptr, (uint32_t)v, (uint32_t)(uintptr_t)d, (uint32_t)radix);
    const uint32_t n = 1 + lab::ret32() % 6;
    for (uint32_t i = 0; i < n; ++i) d[i] = (char)('0' + lab::ret32() % 10);
    d[n] = 0;
    return d;
}
} // namespace

LAB_TEST(0x005AE4B0, 213, ZWINOBJSPRITEHOLDER_vf014) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005AE4B0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.mock(0x006192A9, (void*)&MItoa);
    cm.mock(0x005A0D12, (void*)&MFree);
    cm.sites({0x005AE4D6, 0x005AE51B, 0x005AE579});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT avtA, avtB;
    avtA.set(1, (void*)&MAlloc);
    avtA.set(3, (void*)&Mock3);
    avtB.set(1, (void*)&MAlloc);
    avtB.set(3, (void*)&Mock3);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t nodes[3][0x80];
    alignas(16) uint8_t buf[0x100];
    alignas(16) uint8_t alloc[0x40];
    g_buf = buf;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : nodes) sc.add(n, sizeof n);
    sc.add(buf, sizeof buf);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : nodes) lab::fill(c.rng, n, sizeof n);
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, (i & 1) ? avtA.slot : avtB.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        const uint32_t len = c.rng.below(4);                       // number of nodes
        lab::putp(self, 4, len > 0 ? nodes[0] : nullptr);
        for (uint32_t k = 0; k < 3; ++k) {
            lab::putp(nodes[k], 4, (k + 1 < len) ? nodes[k + 1] : nullptr);
            lab::put32(nodes[k], 8, c.rng.below(6) == 0 ? 0u : 1 + c.rng.below(4));
        }
        lab::put32(self, 0x18, c.rng.below(4));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf014(self, nullptr); });
    }
}
