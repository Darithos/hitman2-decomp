// Differential test: FUN_0056d240 (0x0056D240, __stdcall(params unused), RET 4). The lookup 0x0056D040 (no stack argument, plain RET, ECX ignored) is mocked: it returns 0
// or a mock object whose slot 49 (+0xC4) is a naked mock popping 0 (plain RET, from the original's frame) that logs ECX, its entry EAX (the original: the object pointer)
// and its entry EDX (the original: the vtable), and returns its entry EAX, a partial AL write over it or a random dword. Full EAX compared; junk ECX and params passed.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0056d240.cpp"

namespace {
alignas(16) uint8_t g_obj_56d240[0x40];
uint32_t __cdecl M56D040_56d240() {
    lab::rec(0x0056D040, nullptr);
    return (lab::ret32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)g_obj_56d240;
}
uint32_t g_out_56d240 = 0;
void __cdecl H49_56d240(void* ecxIn, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(49, ecxIn, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: g_out_56d240 = eaxIn; break;
        case 1: g_out_56d240 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_56d240 = lab::ret32(); break;
    }
}
__declspec(naked) void M49_56d240() {   // __thiscall, no stack argument, plain RET; EAX pass-through
    __asm {
        push edx
        push eax
        push ecx
        call H49_56d240
        add  esp, 12
        mov  eax, dword ptr [g_out_56d240]
        ret
    }
}
} // namespace

LAB_TEST(0x0056D240, 22, FUN_0056d240) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);   // __thiscall typedef only to pass a junk ECX; the function pops its one stack argument (RET 4)
    const Fn original = (Fn)0x0056D240;
    lab::CallMocks cm;
    cm.mock(0x0056D040, (void*)&M56D040_56d240);
    cm.sites({0x0056D240});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT vt;
    vt.set(49, (void*)&M49_56d240);
    lab::Scene sc;
    sc.add(g_obj_56d240, sizeof g_obj_56d240);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_obj_56d240, sizeof g_obj_56d240);
        lab::putp(g_obj_56d240, 0, vt.slot);
        void* junk = (void*)(uintptr_t)c.rng.u32();
        void* params = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(junk, params); }, [&] { return h2::impl::FUN_0056d240(junk, nullptr, params); });
    }
}
