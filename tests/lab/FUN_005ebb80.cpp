// Differential test: FUN_005ebb80 (0x005EBB80, __stdcall(obj), RET 4, ECX unused) against the original code. Loop on the byte flag [obj+0x801C]: poll slot 13 (only AL tested), on true run
// slots 26 and 14, re-test the flag, run slot 27, call the kernel32 import in the IAT slot 0x0063B064 with 15 (patched here with a logging __stdcall mock; the real API never runs) and
// re-test. Every mock slot (13, 26, 14, 27) and the sleep mock clear the flag with probability 1/6 so the loop ends after one to several rounds and every flag re-read is driven; the slot-13
// result has a random full EAX with AL 0 or non-zero (only AL may matter). EAX = 0 always.
#include "lab.h"
#include "../../src/engine/FUN_005ebb80.cpp"

namespace {
uint8_t* g_obj5ebb80 = nullptr;
void maybeStop() { if ((lab::ret32() % 6) == 0) g_obj5ebb80[0x801C] = 0; }
template <unsigned S> uint32_t __fastcall MockS(void* self, void*) {
    lab::rec(S, self);
    maybeStop();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (lab::ret32() | 1u) : (lab::ret32() & 0xFFFFFF00u);
}
uint32_t __stdcall MockSleep(uint32_t ms) { lab::rec(0x0063B064u, nullptr, ms); maybeStop(); return lab::ret32(); }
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
}

LAB_TEST(0x005EBB80, 85, FUN_005ebb80) {
    typedef uint32_t(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x005EBB80;
    IatPatch patch(0x0063B064, (void*)&MockSleep);
    lab::MockVT vt;
    vt.set(13, (void*)&MockS<13>);
    vt.set(26, (void*)&MockS<26>);
    vt.set(14, (void*)&MockS<14>);
    vt.set(27, (void*)&MockS<27>);
    alignas(16) uint8_t obj[0x8100];
    g_obj5ebb80 = obj;
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        obj[0x801C] = (c.rng.below(5) == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); }, [&] { return h2::impl::FUN_005ebb80(nullptr, nullptr, obj); });
    }
}
