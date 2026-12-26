// Differential test: FUN_0048a810 (0x0048A810, __thiscall, two stack arguments = name pointer + flag, RET 8). Direct callees: 0x00489E80 (__thiscall, no stack arg: returns a pointer to the list block, mocked
// with a fixed pointer or a null-count list), 0x00619070 (__cdecl, two pointer arguments, mocked: 0 about half of the time). The list block holds the count dword and up to 4 item pointers; each item
// block has its flags dword at +0x84 and the name pointer at +0xA0. The name argument is null, an empty string or a non-empty one; the flag's LOW byte is zero or not while its upper bytes are random
// (only AL is tested). EAX compared in full (the list pointer for an empty list, else the count).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048a810.cpp"

namespace {
void* f8a_list = nullptr;
uint32_t __fastcall f8a_M9E80(void* self, void*) {
    lab::rec(0x00489E80, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(f8a_list));
}
uint32_t __cdecl f8a_M9070(const void* a, const void* b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0u : (r | 2u);
}
}

LAB_TEST(0x0048A810, 114, FUN_0048a810) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    const Fn original = (Fn)0x0048A810;
    lab::CallMocks cm;
    cm.mock(0x00489E80, (void*)&f8a_M9E80);
    cm.mock(0x00619070, (void*)&f8a_M9070);
    cm.sites({0x0048A812, 0x0048A844});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[0x40];
    alignas(16) uint8_t items[4][0xC0];
    alignas(16) uint8_t names[0x40];
    f8a_list = list;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    for (auto& it : items) sc.add(it, sizeof it);
    sc.add(names, sizeof names);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        for (auto& it : items) { lab::fill(c.rng, it, sizeof it); lab::putp(it, 0xA0, names + 0x20); }
        lab::fill(c.rng, names, sizeof names);
        const uint32_t n = c.rng.below(8) == 0 ? 0u : 1u + c.rng.below(4);
        lab::put32(list, 0, n);
        for (uint32_t k = 0; k < 4; ++k) lab::putp(list, 4 + 4 * k, items[k]);
        const char* name;
        switch (c.rng.below(3)) {
            case 0: name = nullptr; break;
            case 1: names[0] = 0; name = reinterpret_cast<const char*>(names); break;
            default: names[0] = static_cast<char>(1 + c.rng.below(100)); name = reinterpret_cast<const char*>(names); break;
        }
        const uint32_t flag = (c.rng.u32() & 0xFFFFFF00u) | (c.rng.coin() ? 0u : (1u + c.rng.below(255)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, flag); }, [&] { return h2::impl::FUN_0048a810(self, nullptr, name, flag); });
    }
}
