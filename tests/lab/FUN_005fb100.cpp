// Differential test: FUN_005fb100 (0x005FB100) against the original code: __thiscall, no stack argument. Three IAT slots: CreateEventA 0x0063B078 (called twice through EDI), CreateThread 0x0063B1C0 (6 args),
// SetThreadPriority 0x0063B1C4 (2 args). LIMIT: the lab maps the exe with unresolved imports, so the real APIs never run and NO thread is ever created: the test patches the three IAT dwords with __stdcall mocks
// that log every argument (the thread-id pointer is a stack address and is not logged; the mock writes 4 bytes through it) and return a full random EAX; SetThreadPriority's EAX reaches the function's EAX
// (upper 24 bits), AL = 1. The slots are restored afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005fb100.cpp"

namespace {
uint32_t __stdcall MCreateEvent(uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(0x0063B078u, nullptr, a, b, cc, d);
    return lab::ret32();
}
uint32_t __stdcall MCreateThread(uint32_t a, uint32_t b, uint32_t cc, uint32_t d, uint32_t e, uint32_t* tid) {
    lab::rec(0x0063B1C0u, nullptr, a, b, cc, d, e);
    *tid = lab::ret32();
    return lab::ret32();
}
uint32_t __stdcall MSetPrio(uint32_t h, uint32_t p) {
    lab::rec(0x0063B1C4u, nullptr, h, p);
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

LAB_TEST(0x005FB100, 87, FUN_005fb100) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB100;
    IatPatch p1(0x0063B078, (void*)&MCreateEvent);
    IatPatch p2(0x0063B1C0, (void*)&MCreateThread);
    IatPatch p3(0x0063B1C4, (void*)&MSetPrio);
    alignas(16) static uint8_t self[0x2C0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb100(self, nullptr); });
    }
}
