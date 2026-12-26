// Differential test: FUN_0042aa30 (0x0042AA30, __thiscall, two string arguments, RET 8) against the original. Slot 1 of `this` (1 argument: the joined path in the callee's stack buffer, logged BY
// CONTENT up to its NUL) is a naked pass-through mock: it returns 0, its own entry EAX (the vtable pointer: callee-EAX rule) or a random value. Directory empty / not empty, names of 0..60 chars.
#include "lab.h"
#include "../../src/engine/FUN_0042aa30.cpp"

namespace {
uint32_t __cdecl H_S1(void* ecxv, uint32_t eaxIn, const char* s) {
    lab::rec(1, ecxv);
    for (uint32_t i = 0; i < 0xD0; ++i) {
        lab::g_env.log.push_back((uint8_t)s[i]);
        if (s[i] == 0) break;
    }
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return 0u;
    if ((r & 3) == 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void Mock_S1() {   // __thiscall, one stack argument (RET 4): H_S1(ecx, eax, arg)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H_S1
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x0042AA30, 108, FUN_0042aa30) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, const char*);
    const Fn original = (Fn)0x0042AA30;
    lab::MockVT vt;
    vt.set(1, (void*)&Mock_S1);
    alignas(16) uint8_t self[0x20];
    alignas(16) char dir[0x40];
    alignas(16) char name[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add((uint8_t*)dir, sizeof dir);
    sc.add((uint8_t*)name, sizeof name);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        memset(dir, 0, sizeof dir);
        memset(name, 0, sizeof name);
        const uint32_t dl = c.rng.below(4) == 0 ? 0 : 1 + c.rng.below(40);
        const uint32_t nl = c.rng.below(61);
        for (uint32_t k = 0; k < dl; ++k) dir[k] = (char)('a' + c.rng.below(26));
        for (uint32_t k = 0; k < nl; ++k) name[k] = (char)('A' + c.rng.below(26));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, dir, name); }, [&] { return h2::impl::FUN_0042aa30(self, nullptr, dir, name); });
    }
}
