// Differential test: FUN_0040edd0 (0x0040EDD0) against the original code: a __thiscall method (ECX unused), one stack argument (RET 4): h = CreateFileA(path, 0x40000000, 0, 0, 4, 0x80, 0);
// `if (h == -1) return 0; SetFilePointer(h, 0, 0, 2); return h;`.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real APIs never run. The test patches the IAT dwords 0x0063B1A0 (CreateFileA, 7 arguments) and 0x0063B07C (SetFilePointer, 4 arguments) with
//   logging __stdcall mocks (CreateFileA fails with -1 about a third of the time, else a random handle; SetFilePointer returns a random EAX that must NOT reach the result) and restores them afterwards.
//   The full EAX is compared (0 on failure, the handle otherwise). The real APIs are not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040edd0.cpp"

namespace {
uint32_t __stdcall MockCreateFile(const char* path, uint32_t acc, uint32_t share, uint32_t sec, uint32_t disp, uint32_t flags, uint32_t tmpl) {
    lab::rec(0x0063B1A0u, nullptr, path, acc, share, sec, disp, flags, tmpl);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : lab::ret32();
}
uint32_t __stdcall MockSetFilePointer(uint32_t h, int32_t lo, void* hi, uint32_t method) {
    lab::rec(0x0063B07Cu, nullptr, h, lo, hi, method);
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

LAB_TEST(0x0040EDD0, 62, FUN_0040edd0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040EDD0;
    IatPatch patch1(0x0063B1A0, (void*)&MockCreateFile);
    IatPatch patch2(0x0063B07C, (void*)&MockSetFilePointer);
    alignas(16) uint8_t self[0x10];
    alignas(16) char path[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, path, sizeof path);
        const char* const p = (i % 5 == 0) ? nullptr : path + (c.rng.u32() & 7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0040edd0(self, nullptr, p); });
    }
}
