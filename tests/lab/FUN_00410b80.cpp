// Differential test: FUN_00410b80 (0x00410B80, register-forwarding: ECX goes unread to 0x00410780, four stack args, RET 0x10). 0x00410780 (thiscall, 2 stack args) is mocked: it logs ECX and
// both arguments and returns an object (with a mock vtable, slot 7 a NAKED pass-through that logs the entry EAX, the flags and the 3 dwords of the record it is given, and sometimes returns
// EAX untouched / only AL written) or null. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00410b80.cpp"

namespace {
uint32_t __cdecl H7(uint32_t eaxIn, void* self, uint32_t flags, void* p) {
    lab::rec(7, self, flags, lab::get32(p, 0), lab::get32(p, 4), lab::get32(p, 8), eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M7() { __asm { push dword ptr [esp + 8]
                                      push dword ptr [esp + 8]
                                      push ecx
                                      push eax
                                      call H7
                                      add  esp, 16
                                      ret  8 } }
} // namespace

LAB_TEST(0x00410B80, 76, FUN_00410b80) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00410B80;
    lab::CallMocks cm;
    cm.mock(0x00410780, (void*)&lab::MockPtr<0x00410780, uint32_t, uint32_t>::fn);
    cm.sites({0x00410B8A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t obj[0x40], recv[0x10];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(recv, sizeof recv);
    lab::g_retPtrs = {obj, nullptr};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, recv, sizeof recv);
        lab::putp(obj, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = c.rng.u32();
        void* const e = (void*)(uintptr_t)(0x1000u + c.rng.below(0x100) * 16u);
        void* const x = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(e, x, a, b, cc, d); }, [&] { return h2::impl::FUN_00410b80(e, x, a, b, cc, d); });
    }
    lab::g_retPtrs.clear();
}
