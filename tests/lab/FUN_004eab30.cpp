// Differential test: FUN_004eab30 (0x004EAB30; thiscall, one stack argument, RET 4) against the original. Direct callees mocked (all __thiscall, one stack argument, RET 4): 0x004C4D20 (ECX = this, arg = stream),
// 0x0042BDC0 (>>int: the value), 0x0042BE80 / 0x0042BEC0 (>>float*: log the pointer and the 12 / 36 bytes behind it). The stream object has a mock vtable whose slot 4 ([[stream]+0x10], two stack arguments
// (pointer, size), RET 8) is a NAKED pass-through returning its entry EAX unchanged / only AL written / a random EAX; it logs the pointer, the size and the bytes behind the pointer (the entry EAX is
// the pointer / the vtable pointer / the previous result, all equal in both runs). The original ends `mov al,1`: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004eab30.cpp"

namespace {
alignas(16) uint8_t g_self_4eab30[0x180];
uint32_t g_out_4eab30 = 0;
uint32_t __fastcall MF12_4eab30(void* self, void*, const uint8_t* p) {
    lab::rec(0x0042BE80, self, (uint32_t)(uintptr_t)p);
    for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(p[k]);
    return lab::ret32();
}
uint32_t __fastcall MF36_4eab30(void* self, void*, const uint8_t* p) {
    lab::rec(0x0042BEC0, self, (uint32_t)(uintptr_t)p);
    for (int k = 0; k < 36; ++k) lab::g_env.log.push_back(p[k]);
    return lab::ret32();
}
void __cdecl HW_4eab30(void* ecxIn, uint32_t eaxIn, const uint8_t* p, uint32_t n) {
    lab::rec(4, ecxIn, (uint32_t)(uintptr_t)p, n);
    for (uint32_t k = 0; k < n && k < 16; ++k) lab::g_env.log.push_back(p[k]);
    switch (lab::ret32() % 3) {
        case 0: g_out_4eab30 = eaxIn; break;
        case 1: g_out_4eab30 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_4eab30 = lab::ret32(); break;
    }
}
__declspec(naked) void MW_4eab30() {      // thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HW_4eab30
        add  esp, 16
        mov  eax, dword ptr [g_out_4eab30]
        ret  8
    }
}
} // namespace

LAB_TEST(0x004EAB30, 297, FUN_004eab30) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EAB30;
    alignas(16) uint8_t stream[0x20];
    lab::MockVT vt;
    vt.set(4, (void*)&MW_4eab30);
    lab::CallMocks cm;
    cm.mock(0x004C4D20, (void*)&lab::MockU32<0x004C4D20, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&MF12_4eab30);
    cm.mock(0x0042BEC0, (void*)&MF36_4eab30);
    cm.sites({0x004EAB39, 0x004EAB47, 0x004EAB75, 0x004EAB83, 0x004EAB91, 0x004EAB9F, 0x004EABAD, 0x004EABFB, 0x004EAC0D});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_4eab30, sizeof g_self_4eab30);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_4eab30, sizeof g_self_4eab30);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_4eab30, stream); }, [&] { return h2::impl::FUN_004eab30(g_self_4eab30, nullptr, stream); });
    }
}
