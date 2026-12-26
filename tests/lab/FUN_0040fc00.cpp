// Differential test: FUN_0040fc00 (0x0040FC00) against the original code: a __thiscall method (ECX unused, no stack argument, plain RET) that calls GetSystemTimeAsFileTime(&buf) on an 8-byte stack buffer
// and returns the buffer in EDX:EAX (`mov eax,[esp] ; mov edx,[esp+4]`).
//   LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs. The test patches the IAT dword 0x0063B098 (KERNEL32!GetSystemTimeAsFileTime, in the lab private copy of the image)
//   with a __stdcall mock (1 argument) that fills the whole 8 bytes behind the pointer with random dwords (the pointer itself is a stack address and is not logged) and restores the slot afterwards.
//   EAX (low dword) is compared through Both(); EDX (high dword) is captured from the 64-bit return of both sides and compared right after. The real API is not exercised.
#include "lab.h"
#include "../../src/engine/FUN_0040fc00.cpp"

namespace {
void __stdcall MockGetSystemTime(uint32_t* ft) {
    lab::rec(0x0063B098u, nullptr);
    ft[0] = lab::ret32();
    ft[1] = lab::ret32();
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

LAB_TEST(0x0040FC00, 26, FUN_0040fc00) {
    typedef uint64_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040FC00;
    IatPatch patch(0x0063B098, (void*)&MockGetSystemTime);
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t hiO = 0, hiM = 0;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { const uint64_t v = original(self); hiO = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); },
                  [&] { const uint64_t v = h2::impl::FUN_0040fc00(self, nullptr); hiM = static_cast<uint32_t>(v >> 32); return static_cast<uint32_t>(v); });
        c.eq32(hiO, hiM, "EDX (high dword)");
    }
}
