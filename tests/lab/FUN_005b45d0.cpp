// Differential test: FUN_005b45d0 (0x005B45D0, __thiscall(a1, entry, extra), RET 0xC): allocate a 30-byte node (allocator global 0x006A8C58 slot 1 with the argument 0x1E, or CRT malloc 0x005A0D7B,
// __cdecl, mocked at its site 0x005B45EA, when the global is null), copy the 26-byte `entry` into it, store `extra` at node+0x1A, call 0x005B4080(this+4, a1, node) (__thiscall, RET 8, mocked at
// its site 0x005B4613: a NAKED pass-through that logs its entry EAX, ECX and both arguments and returns the entry EAX / AL-patched / random: the original enters it with EAX = extra) and return the
// result of slot 1 of the object embedded at this+0xA (a NAKED pass-through again: the original enters it with EAX = the result of 0x005B4080, ECX = this+0xA, EDX = its vtable, one argument).
// Both allocation mocks return the same test node block. EAX is compared in full; the node block is compared by the Scene.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b45d0.cpp"

namespace {
uint8_t* g_node = nullptr;
uint32_t __cdecl MMalloc(uint32_t n) { lab::rec(0x005A0D7B, nullptr, n); return (uint32_t)(uintptr_t)g_node; }
uint32_t __fastcall MAlloc1(void* self, void*, uint32_t n) { lab::rec(1, self, n); return (uint32_t)(uintptr_t)g_node; }
uint32_t __cdecl H4080(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(0x005B4080, ecxIn, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
// entry: [esp+4] = a1, [esp+8] = node; RET 8
__declspec(naked) void M4080() { __asm { push dword ptr [esp + 8]
                                         push dword ptr [esp + 8]
                                         push ecx
                                         push eax
                                         call H4080
                                         add  esp, 16
                                         ret  8 } }
uint32_t __cdecl HSub(uint32_t eaxIn, void* ecxIn, uint32_t edxIn, uint32_t a) {
    lab::rec(0xA001, ecxIn, edxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
// entry: [esp+4] = node; RET 4
__declspec(naked) void MSub() { __asm { push dword ptr [esp + 4]
                                        push edx
                                        push ecx
                                        push eax
                                        call HSub
                                        add  esp, 16
                                        ret  4 } }
}

LAB_TEST(0x005B45D0, 89, FUN_005b45d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*, uint32_t);
    const Fn original = (Fn)0x005B45D0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.mock(0x005B4080, (void*)&M4080);
    cm.sites({0x005B45EA, 0x005B4613});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT avt, svt;
    avt.set(1, (void*)&MAlloc1);
    svt.set(1, (void*)&MSub);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t alloc[0x20];
    alignas(16) uint8_t entry[0x20];
    alignas(16) uint8_t node[0x40];
    g_node = node;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(node, sizeof node);
    sc.add(entry, sizeof entry);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, entry, sizeof entry);
        lab::fill(c.rng, node, sizeof node);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(self, 0xA, svt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0);
        else sc.globalPtr(0x006A8C58, alloc, 0);
        const uint32_t a1 = c.rng.u32(), extra = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, entry, extra); }, [&] { return h2::impl::FUN_005b45d0(self, nullptr, a1, entry, extra); });
    }
}
