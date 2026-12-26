// Differential test: FUN_0040fc20 (0x0040FC20) against the original code: a __thiscall method (ECX unused), three stack arguments (RET 0xC): FileTimeToLocalFileTime(&arg1 /*the two dwords arg1, arg2*/,
// (FILETIME*)0x006A5AB8) ; r = FileTimeToSystemTime((FILETIME*)0x006A5AB8, systemTime) ; return (r & 0xFFFFFF00) | (r != 0) (`setnz al`: only AL is written).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real APIs never run. The test patches the IAT dwords 0x0063B0A0 (FileTimeToLocalFileTime) and 0x0063B09C (FileTimeToSystemTime, in the lab
//   private copy of the image) with __stdcall mocks. Mock 1 logs BOTH dwords behind its first pointer (they must be arg1, arg2: the pointer is the address of the first stack argument, a stack address that
//   is not itself comparable), the second pointer (the global 0x006A5AB8 by ADDRESS) and writes 8 random bytes through it (the real API would: the global is declared, so it is compared afterwards).
//   Mock 2 logs the global pointer, the SYSTEMTIME pointer and the 8 bytes behind the global (what mock 1 wrote), fills the 16-byte SYSTEMTIME block and returns a random full EAX (zero about half the time).
//   The full EAX is compared. The real APIs are not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040fc20.cpp"

namespace {
uint32_t __stdcall MockToLocal(const uint32_t* ft, uint32_t* out) {
    lab::rec(0x0063B0A0u, nullptr, ft[0], ft[1], out);
    out[0] = lab::ret32();
    out[1] = lab::ret32();
    return lab::ret32();
}
uint32_t __stdcall MockToSystem(const uint32_t* ft, uint32_t* st) {
    lab::rec(0x0063B09Cu, nullptr, ft, st, ft[0], ft[1]);
    for (int k = 0; k < 4; ++k) st[k] = lab::ret32();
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

LAB_TEST(0x0040FC20, 40, FUN_0040fc20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, void*);
    const Fn original = (Fn)0x0040FC20;
    IatPatch patch1(0x0063B0A0, (void*)&MockToLocal);
    IatPatch patch2(0x0063B09C, (void*)&MockToSystem);
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t st[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(st, sizeof st);
    sc.global(0x006A5AB8, 8);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, st, sizeof st);
        sc.randomizeGlobals(c.rng);
        const uint32_t lo = c.rng.u32(), hi = c.rng.u32();
        void* const sp = st + (c.rng.u32() & 3) * 4;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lo, hi, sp); }, [&] { return h2::impl::FUN_0040fc20(self, nullptr, lo, hi, sp); });
    }
}
