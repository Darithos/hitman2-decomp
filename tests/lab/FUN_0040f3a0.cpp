// Differential test: FUN_0040f3a0 (0x0040F3A0) against the original code: a __thiscall method (ECX unused), one stack argument (RET 4): `r = DeleteFileA(path); return (r & 0xFFFFFF00) | (r != 0)`
// (`test eax,eax ; setnz al`: only AL is written).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B05C (KERNEL32!DeleteFileA, in the lab private copy of the image) with a __stdcall
//   mock (1 argument, logged) that returns a random full EAX (zero about a quarter of the time, otherwise junk including values with only the upper bits set), and restores the slot afterwards.
//   The full EAX is compared. The real DeleteFileA is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040f3a0.cpp"

namespace {
uint32_t __stdcall MockDeleteFile(const char* path) {
    lab::rec(0x0063B05Cu, nullptr, path);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return 0u;
        case 1: return lab::ret32() & 0xFFFFFF00u;          // non-zero only in the upper bits: AL = 1 is the function answer when the dword is non-zero, EAX keeps the upper bits
        case 2: return 1u;
        default: return lab::ret32();
    }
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

LAB_TEST(0x0040F3A0, 19, FUN_0040f3a0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040F3A0;
    IatPatch patch(0x0063B05C, (void*)&MockDeleteFile);
    alignas(16) uint8_t self[0x10];
    alignas(16) char path[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, path, sizeof path);
        const char* const p = path + (c.rng.u32() & 7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0040f3a0(self, nullptr, p); });
    }
}
