// Differential test: FUN_00418c60 (0x00418C60, __thiscall, no stack argument) against the original code.
//   0x005B3060 (site 0x00418C69; __thiscall, RET, `mov eax,[ecx] ; ret`): mocked, logs ECX (must be this+0x1E98), returns a random text pointer value.
//   SetWindowTextA through the IAT dword 0x0063B204: LIMIT: the lab maps the exe with UNRESOLVED imports, so the real API never runs; the test patches the IAT dword
//   (in the lab's private copy of the image) with a __stdcall mock (2 arguments, like the API) that logs hwnd and the text pointer and returns a random full EAX
//   (= the function's EAX), and restores the slot afterwards. this+0x7D8 (hwnd) is random per case; the mock of 0x005B3060 also rewrites it so the read
//   AFTER the call is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00418c60.cpp"

namespace {
uint8_t* g_uy0a_self;
uint32_t __stdcall uy0a_MSetWindowText(uint32_t hwnd, uint32_t text) {
    lab::rec(0x0063B204u, nullptr, hwnd, text);
    return lab::ret32();
}
uint32_t __fastcall uy0a_M5B3060(void* ecx, void*) {
    lab::rec(0x005B3060u, ecx);
    if (lab::ret32() & 1) lab::put32(g_uy0a_self, 0x7D8, lab::ret32());   // memory may change in the callee: the original re-reads [this+0x7D8] after it
    return lab::ret32();
}
struct uy0a_IatPatch {
    uintptr_t slot; uint32_t old;
    uy0a_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~uy0a_IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x00418C60, 30, FUN_00418c60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00418C60;
    uy0a_IatPatch patch(0x0063B204, (void*)&uy0a_MSetWindowText);
    lab::CallMocks cm;
    cm.mock(0x005B3060, (void*)&uy0a_M5B3060);
    cm.sites({0x00418C69});
    if (!cm.ok()) { c.fail("CallMocks setup failed"); return; }
    alignas(16) static uint8_t self[0x1EA0];
    g_uy0a_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00418c60(self, nullptr); });
    }
}
