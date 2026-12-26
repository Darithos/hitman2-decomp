// Differential test: FUN_0040f100 (0x0040F100) against the original code: a __thiscall method, one stack argument (RET 4): h = CreateFileA(path, 0x40000000, 0, 0, 2, 0x80, 0); if h == -1 return 0xFFFFFF00
// (`xor al,al` with EAX = -1); otherwise r = this.vf7(h) (call [vt+0x1C], one stack argument, target 0x0040EE10 = jmp CloseHandle) and return (r & 0xFFFFFF00) | 1 (`mov al,1`).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B1A0 (KERNEL32!CreateFileA, in the lab private copy of the image) with a __stdcall
//   mock (7 arguments logged) that returns INVALID_HANDLE_VALUE about a third of the time, else a random handle, and restores the slot afterwards. The vtable slot 7 is a mock returning a random FULL EAX
//   (the real target writes all of EAX: CloseHandle); the full EAX is compared on both paths. The real CreateFileA / CloseHandle are not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040f100.cpp"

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

LAB_TEST(0x0040F100, 57, FUN_0040f100) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040F100;
    IatPatch patch(0x0063B1A0, (void*)&MockCreateFile);
    lab::MockVT vt;
    vt.set(7, (void*)&lab::MockU32<7, uint32_t>::fn);
    alignas(16) uint8_t self[0x20];
    alignas(16) char path[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, path, sizeof path);
        lab::putp(self, 0, vt.slot);
        const char* const p = path + (c.rng.u32() & 7);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p); }, [&] { return h2::impl::FUN_0040f100(self, nullptr, p); });
    }
}
