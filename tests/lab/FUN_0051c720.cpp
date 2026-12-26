// Differential test: FUN_0051c720 (0x0051C720, __thiscall, no stack argument, plain RET) against the original code.
// this's mock vtable: slot 311 (`call [eax+0x4DC]`, no stack argument) returns 0 or a pointer to a second mock object (the path where it returns its entry EAX, the vtable pointer, is not driven: the
// original would then use the vtable pointer as an object and call through code bytes); that object's mock vtable has slot 170 (`call [edx+0x2A8]`, no stack argument; returns 3 about half of the time,
// else its entry EAX / random) and slot 171 (`call [eax+0x2AC]`, two stack arguments 0, 0; RET 8). All are NAKED EAX pass-throughs that log ECX, the arguments and the ENTRY EAX. The full EAX is
// compared; the four bytes at +0x1170..+0x1173 are the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0051c720.cpp"

namespace {
uint8_t* g_obj = nullptr;
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H311(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return 0u;
        case 1: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_obj));
        default: return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_obj));
    }
}
uint32_t __cdecl H170(uint32_t id, void* self, uint32_t eaxIn) {
    lab::rec(id, self, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return 3u;
        case 1: return 3u;
        case 2: return Leak(eaxIn);
        default: return lab::ret32() & 0xFFu;
    }
}
uint32_t __cdecl H171(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M311() { __asm { push eax
                                        push ecx
                                        push 311
                                        call H311
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M170() { __asm { push eax
                                        push ecx
                                        push 170
                                        call H170
                                        add  esp, 12
                                        ret } }
__declspec(naked) void M171() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 171
                                        call H171
                                        add  esp, 20
                                        ret  8 } }
} // namespace

LAB_TEST(0x0051C720, 78, FUN_0051c720) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051C720;
    lab::MockVT svt, ovt;
    svt.set(311, (void*)&M311);
    ovt.set(170, (void*)&M170);
    ovt.set(171, (void*)&M171);
    alignas(16) uint8_t self[0x1200];
    alignas(16) uint8_t obj[0x40];
    g_obj = obj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, svt.slot);
        lab::putp(obj, 0, ovt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051c720(self, nullptr); });
    }
}
