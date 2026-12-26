// Differential test: FUN_0040eda0 (0x0040EDA0) against the original code: a __thiscall method (ECX unused), one stack argument (RET 4): CreateFileA(path, 0x80000000, 1, 0, 3, 0x10000080, 0) and
// `return h == -1 ? 0 : h`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B1A0 (KERNEL32!CreateFileA, in the lab private copy of the image) with a __stdcall
//   mock (7 arguments, logged: the path POINTER and the six constants) that returns INVALID_HANDLE_VALUE about a third of the time, else a random handle, and restores the slot afterwards. The full EAX
//   (0 on failure, the handle otherwise) is compared. The real CreateFileA is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040eda0.cpp"

namespace {
uint32_t __stdcall MockCreateFile(const char* path, uint32_t acc, uint32_t share, uint32_t sec, uint32_t disp, uint32_t flags, uint32_t tmpl) {
    lab::rec(0x0063B1A0u, nullptr, path, acc, share, sec, disp, flags, tmpl);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : lab::ret32();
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

LAB_TEST(0x0040EDA0, 43, FUN_0040eda0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040EDA0;
    IatPatch patch(0x0063B1A0, (void*)&MockCreateFile);
    alignas(16) uint8_t self[0x10];
    alignas(16) char path[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, path, sizeof path);
        const char* const p = (i % 5 == 0) ? nullptr : path + (c.rng.u32() & 7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0040eda0(self, nullptr, p); });
    }
}
