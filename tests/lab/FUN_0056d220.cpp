// Differential test: FUN_0056d220 (0x0056D220, __stdcall(params unused), RET 4). The lookup 0x0056D040 (no stack argument, plain RET, ECX ignored) is mocked: it returns 0
// or a mock object whose slot 48 (+0xC0) is a naked mock popping 0 (plain RET, from the original's frame) that logs ECX, its entry EAX (the original: the object pointer)
// and its entry EDX (the original: the vtable), and returns its entry EAX, a partial AL write over it or a random dword. Full EAX compared; junk ECX and params passed.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0056d220.cpp"

namespace {
alignas(16) uint8_t g_obj_56d220[0x40];
uint32_t __cdecl M56D040_56d220() {
    lab::rec(0x0056D040, nullptr);
    return (lab::ret32() % 3 == 0) ? 0u : (uint32_t)(uintptr_t)g_obj_56d220;
}
uint32_t g_out_56d220 = 0;
void __cdecl H48_56d220(void* ecxIn, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(48, ecxIn, eaxIn, edxIn);
    switch (lab::ret32() % 3) {
        case 0: g_out_56d220 = eaxIn; break;
        case 1: g_out_56d220 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_56d220 = lab::ret32(); break;
    }
}
__declspec(naked) void M48_56d220() {   // __thiscall, no stack argument, plain RET; EAX pass-through
    __asm {
        push edx
        push eax
        push ecx
        call H48_56d220
        add  esp, 12
        mov  eax, dword ptr [g_out_56d220]
        ret
    }
}
} // namespace

LAB_TEST(0x0056D220, 22, FUN_0056d220) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);   // __thiscall typedef only to pass a junk ECX; the function pops its one stack argument (RET 4)
    const Fn original = (Fn)0x0056D220;
    lab::CallMocks cm;
    cm.mock(0x0056D040, (void*)&M56D040_56d220);
    cm.sites({0x0056D220});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::MockVT vt;
    vt.set(48, (void*)&M48_56d220);
    lab::Scene sc;
    sc.add(g_obj_56d220, sizeof g_obj_56d220);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_obj_56d220, sizeof g_obj_56d220);
        lab::putp(g_obj_56d220, 0, vt.slot);
        void* junk = (void*)(uintptr_t)c.rng.u32();
        void* params = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(junk, params); }, [&] { return h2::impl::FUN_0056d220(junk, nullptr, params); });
    }
}
