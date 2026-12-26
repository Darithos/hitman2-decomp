// Differential test: FUN_0040f1c0 (0x0040F1C0) against the original code: a __thiscall method (ECX unused), three stack arguments (RET 0xC): `r = WriteFile(handle, buf, count, &count, 0)` where the
// "bytes written" pointer is the address of the caller-pushed THIRD ARGUMENT, then `return (r & 0xFFFFFF00) | (r != 0)` (`setnz al`: only AL is written).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B060 (KERNEL32!WriteFile, in the lab private copy of the image) with a __stdcall
//   mock (5 arguments). It logs handle, buf, count, the VALUE behind the written-count pointer (it must equal `count`: shows the pointer refers to the argument), and the overlapped argument (0), then
//   stores a random dword through the pointer (the real API would) and returns a random full EAX (zero about a quarter of the time). Stack addresses differ between the original and ours, so the pointer
//   itself is not logged, only what it points at. The full EAX is compared. The real WriteFile is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040f1c0.cpp"

namespace {
uint32_t __stdcall MockWriteFile(uint32_t h, const void* buf, uint32_t count, uint32_t* written, void* overlapped) {
    lab::rec(0x0063B060u, nullptr, h, buf, count, written ? *written : 0xDEADBEEFu, overlapped);
    if (written) *written = lab::ret32();
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return 0u;
        case 1: return lab::ret32() & 0xFFFFFF00u;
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

LAB_TEST(0x0040F1C0, 36, FUN_0040f1c0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const void*, uint32_t);
    const Fn original = (Fn)0x0040F1C0;
    IatPatch patch(0x0063B060, (void*)&MockWriteFile);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t buf[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, buf, sizeof buf);
        const uint32_t h = c.rng.u32(), count = c.rng.u32();
        const void* const b = buf + (c.rng.u32() & 15);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, h, b, count); }, [&] { return h2::impl::FUN_0040f1c0(self, nullptr, h, b, count); });
    }
}
