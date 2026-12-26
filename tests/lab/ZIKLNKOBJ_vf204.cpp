// Differential test: ZIKLNKOBJ_vf204 (0x00470780) against the original code. `mov eax,[esp+0xc]; mov ecx,[ecx+0x6c]; mov [esp+0xc],eax; jmp 0x00613860`: a tail call with
// ECX = a loaded field, three stack arguments, and EAX = the third argument at the jump. The real callee returns WITHOUT writing EAX when [ecx+0x264] is 0 (`ret 0xc`), so the
// lab mock of 0x00613860 is a naked stub that sometimes returns its entry EAX unchanged (and otherwise a scripted value): the test fails when the EAX preload is missing.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf204.cpp"

namespace {
uint32_t __cdecl H613860(uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00613860, reinterpret_cast<void*>(static_cast<uintptr_t>(ecxv)), a1, a2, a3);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // the callee's `ret 0xc` path: EAX untouched
    return lab::ret32();
}
__declspec(naked) void M613860() {                 // __thiscall, 3 stack args, RET 12: H613860(ecx, eax, a1, a2, a3)
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H613860
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x00470780, 16, ZIKLNKOBJ_vf204) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00470780;
    lab::CallMocks cm;
    cm.mock(0x00613860, (void*)&M613860);
    cm.sites({0x0047078B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_vf204(self, nullptr, a1, a2, a3); });
    }
}
