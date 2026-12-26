// Differential test: ZEventList_Update (0x004251B0, __thiscall, no stack arguments, plain RET, EAX = a leftover of the last callee) against the original code.
// Global g_pSysInterface (0x006A8C64, pointer, read several times) with an own 0x2000-byte block (offsets 0x30 / 0x38 dwords, 0x98 engine pointer, 0x195B unaligned dword) and an engine block
// of 0x6000 bytes ([+0xB9C] byte, [+0x5D2B] unaligned dword). Mocked at their sites: 0x00425530 (__thiscall, no args, result overwritten), and four callees whose results reach EAX, all as naked
// pass-through mocks (entry EAX logged and sometimes returned unchanged: the callee-EAX rule): 0x0040D7D0 (no args, returns the event or 0 / its entry EAX = the array pointer), 0x00424330
// (1 arg), 0x004248F0 (2 args, ECX = 0x006A8330), 0x004248A0 (1 arg, ECX = 0x006A8330). Events are 0x80-byte blocks (flags +0x24, +0x1C, +0x20, +0x28, +0x48 random with boundary cases).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEventList_Update.cpp"

namespace {
uint32_t __cdecl MB(uint32_t addr, uint32_t entryEax, void* self, uint32_t a, uint32_t b) {
    lab::rec(addr, self, entryEax, a, b);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return entryEax;
    return r;
}
uint32_t __cdecl MB40D7D0(uint32_t entryEax, void* self) {
    lab::rec(0x0040D7D0, self, entryEax);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return entryEax;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)lab::retPtr();
    }
}
__declspec(naked) void __fastcall M40D7D0(void* /*self*/, void* /*edx*/) { __asm { push ecx
                                                                             push eax
                                                                             call MB40D7D0
                                                                             add  esp, 8
                                                                             ret } }
__declspec(naked) void __fastcall M424330(void* /*self*/, void* /*edx*/, uint32_t /*a*/) { __asm { push 0
                                                                                           push dword ptr [esp + 8]
                                                                                           push ecx
                                                                                           push eax
                                                                                           push 0x00424330
                                                                                           call MB
                                                                                           add  esp, 20
                                                                                           ret  4 } }
__declspec(naked) void __fastcall M4248A0(void* /*self*/, void* /*edx*/, uint32_t /*a*/) { __asm { push 0
                                                                                           push dword ptr [esp + 8]
                                                                                           push ecx
                                                                                           push eax
                                                                                           push 0x004248A0
                                                                                           call MB
                                                                                           add  esp, 20
                                                                                           ret  4 } }
__declspec(naked) void __fastcall M4248F0(void* /*self*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/) { __asm { push dword ptr [esp + 8]
                                                                                                             push dword ptr [esp + 8]
                                                                                                             push ecx
                                                                                                             push eax
                                                                                                             push 0x004248F0
                                                                                                             call MB
                                                                                                             add  esp, 20
                                                                                                             ret  8 } }
}

LAB_TEST(0x004251B0, 306, ZEventList_Update) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004251B0;
    lab::CallMocks cm;
    cm.mock(0x00425530, (void*)&lab::MockU32<0x00425530>::fn);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004248F0, (void*)&M4248F0);
    cm.mock(0x004248A0, (void*)&M4248A0);
    cm.sites({0x004251D0, 0x0042522C, 0x00425255, 0x004252A7, 0x004252C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arr[0x100];
    alignas(16) static uint8_t sysblk[0x2000];
    alignas(16) static uint8_t engine[0x6000];
    alignas(16) uint8_t ev[3][0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arr, sizeof arr);
    sc.add(engine, sizeof engine);
    sc.add(ev, sizeof ev);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, engine, sizeof engine);
        lab::fill(c.rng, ev, sizeof ev);
        lab::putp(sysblk, 0x98, engine);
        lab::putp(self, 4, arr);
        lab::put32(self, 0x10, c.rng.below(8) == 0 ? 0u : 1 + c.rng.below(5));
        engine[0xB9C] = c.rng.coin() ? 0 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t ownerPick = c.rng.below(10);
        lab::put32(engine, 0x5D2B, ownerPick < 4 ? 0u : (ownerPick < 7 ? (uint32_t)(uintptr_t)ev[c.rng.below(3)] : c.rng.u32()));
        const int32_t lim = (int32_t)c.rng.u32();
        lab::put32(sysblk, 0x38, (uint32_t)lim);
        for (int e = 0; e < 3; ++e) {
            ev[e][0x24] = c.rng.below(4) == 0 ? (uint8_t)(c.rng.u32() & ~0x10u) : (uint8_t)(c.rng.u32() | 0x10u);
            const uint32_t k = c.rng.below(4);
            lab::put32(ev[e], 0x1C, k == 0 ? 0u : (k == 1 ? (uint32_t)(lim + (int32_t)c.rng.below(3) - 1) : c.rng.u32()));
            uint32_t f20 = c.rng.u32();
            if (c.rng.coin()) f20 |= 0x100; else f20 &= ~0x100u;
            lab::put32(ev[e], 0x20, f20);
            lab::put32(ev[e], 0x28, c.rng.below(3) == 0 ? 0u : c.rng.u32() | 1u);
        }
        lab::g_retPtrs = {ev[0], ev[1], ev[2], ev[1], ev[0]};
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEventList_Update(self, nullptr); });
    }
}
