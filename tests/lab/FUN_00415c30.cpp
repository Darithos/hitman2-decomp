// Differential test: FUN_00415c30 (0x00415C30, ECX = module handle, plain RET, no stack argument) against the original code.
//   GetModuleFileNameA through the IAT dword 0x0063B194: LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs; the test patches the IAT dword (in
//   the lab's private copy of the image) with a __stdcall mock (3 arguments, like the API) that logs all three, writes a NUL-terminated random path (0..80 characters from a
//   set with '\\', so with and without a backslash, also at the end) into the buffer and returns its length, and restores the slot afterwards.
//   0x005A0E90 _strrchr (site 0x00415C4C; __cdecl, ignores ECX: `or ecx,-1` first): mocked with a __cdecl mock that logs both arguments and returns what the real strrchr
//   returns for the buffer (the last '\\' or 0).
//   Global: the 1000-byte buffer 0x006A5D08 (written by the API mock, passed by address): declared over its whole extent, random before each case, compared afterwards.
//   0x00683B2C is only returned as an address (ECX == 0 case, a quarter of the cases).
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00415c30.cpp"

namespace {
uint32_t __stdcall uy0c_MGetModuleFileName(uint32_t h, char* buf, uint32_t n) {
    lab::rec(0x0063B194u, nullptr, h, (uint32_t)(uintptr_t)buf, n);
    static const char set[] = "ab\\c.:Z\\";
    const uint32_t len = lab::ret32() % 81;
    for (uint32_t k = 0; k < len; ++k) buf[k] = set[lab::ret32() % 8];
    buf[len] = 0;
    return len;
}
uint32_t __cdecl uy0c_MStrrchr(const char* s, int ch) {
    lab::rec(0x005A0E90u, nullptr, (uint32_t)(uintptr_t)s, (uint32_t)ch);
    return (uint32_t)(uintptr_t)strrchr(s, ch);
}
struct uy0c_IatPatch {
    uintptr_t slot; uint32_t old;
    uy0c_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~uy0c_IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00415C30, 54, FUN_00415c30) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00415C30;
    uy0c_IatPatch patch(0x0063B194, (void*)&uy0c_MGetModuleFileName);
    lab::CallMocks cm;
    cm.mock(0x005A0E90, (void*)&uy0c_MStrrchr);
    cm.sites({0x00415C4C});
    if (!cm.ok()) { c.fail("CallMocks setup failed"); return; }
    lab::Scene sc;
    sc.global(0x006A5D08, 0x3E8);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        void* const h = (c.rng.below(4) == 0) ? nullptr : (void*)(uintptr_t)(c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(h); }, [&] { return h2::impl::FUN_00415c30(h, nullptr); });
    }
}
