// Differential test: FUN_0040f380 (0x0040F380) against the original code: a __thiscall method (ECX unused), two stack arguments (RET 8): `return CopyFileA(src, dst, 1)` (EAX = the API result, in full).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B094 (KERNEL32!CopyFileA, in the lab private copy of the image) with a __stdcall
//   mock (3 arguments, logged: the two pointers and the constant 1) that returns a random full EAX, and restores the slot afterwards. The real CopyFileA is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040f380.cpp"

namespace {
uint32_t __stdcall MockCopyFile(const char* src, const char* dst, uint32_t failIfExists) {
    lab::rec(0x0063B094u, nullptr, src, dst, failIfExists);
    return lab::ret32();
}
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x0040F380, 21, FUN_0040f380) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, const char*);
    const Fn original = (Fn)0x0040F380;
    IatPatch patch(0x0063B094, (void*)&MockCopyFile);
    alignas(16) uint8_t self[0x10];
    alignas(16) char names[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(names, sizeof names);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, names, sizeof names);
        const char* const src = names + (c.rng.u32() & 15);
        const char* const dst = names + 0x20 + (c.rng.u32() & 15);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src, dst); }, [&] { return h2::impl::FUN_0040f380(self, nullptr, src, dst); });
    }
}
