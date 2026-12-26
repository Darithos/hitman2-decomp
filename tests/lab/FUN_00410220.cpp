// Differential test: FUN_00410220 (0x00410220) against the original code: a __thiscall method (ECX unused), one stack argument (RET 4): GetDiskFreeSpaceExA(path, S, S+0x10, S+8) on a 0x18-byte stack
// frame S, then EDX:EAX = [S], [S+4] when the API returned non-zero, else 0:0.
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B0AC (KERNEL32!GetDiskFreeSpaceExA, in the lab private copy of the image) with a
//   __stdcall mock (4 arguments) that logs the path POINTER and the DISTANCES of the three out pointers from the first one (+0x10 and +0x08 expected: stack addresses differ between the two runs), fills
//   all 0x18 bytes of the frame region through them with random dwords and returns a random EAX (zero about half the time). EAX is compared through Both(); EDX is captured from the 64-bit return of both
//   sides and compared right after. The real API is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_00410220.cpp"

namespace {
uint32_t __stdcall MockDiskFree(const char* path, uint32_t* p2, uint32_t* p3, uint32_t* p4) {
    lab::rec(0x0063B0ACu, nullptr, path, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p3) - reinterpret_cast<uintptr_t>(p2)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p4) - reinterpret_cast<uintptr_t>(p2)));
    p2[0] = lab::ret32(); p2[1] = lab::ret32();             // slot +0x00 (the one that is returned)
    p4[0] = lab::ret32(); p4[1] = lab::ret32();             // slot +0x08
    p3[0] = lab::ret32(); p3[1] = lab::ret32();             // slot +0x10
    const uint32_t r = lab::ret32();
    return (r & 1) ? ((r & 0xFFFFFF00u) | 1u) : 0u;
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

LAB_TEST(0x00410220, 57, FUN_00410220) {
    typedef uint64_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x00410220;
    IatPatch patch(0x0063B0AC, (void*)&MockDiskFree);
    alignas(16) uint8_t self[0x10];
    alignas(16) char path[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(path, sizeof path);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, path, sizeof path);
        const char* const p = path + (c.rng.u32() & 7);
        uint32_t hiO = 0, hiM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const uint64_t v = original(self, p); hiO = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); },
                  [&] { const uint64_t v = h2::impl::FUN_00410220(self, nullptr, p); hiM = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); });
        c.eq32(hiO, hiM, "EDX (high dword)");
    }
}
