// Differential test: ZTRACKLNKHM2_vf407 (0x0050C1E0) against the original code. EAX = the result of this.vf404(1), compared in full.
// Global fixture: 0x006A8C64 (lab::SysIf; read once). Mocks: direct 0x00613960 (ECX = this+0x6C, 1 arg; four calls), 0x0050A5F0 (ECX = this, EDX = id); this slot 203 (3 args); the engine's +0xAE0 object slot 0
// (string-id lookup, naked EAX pass-through: logs the ENTRY EAX = the vtable pointer of the object and sometimes returns it unchanged); this slot 404 (naked EAX pass-through: the original's EAX at the call is the
// 0x0050A5F0 result; the mock sometimes returns its entry EAX unchanged, so a missing preload shows in the return value). The vtable pointer of this is swapped by the slot-203 mock sometimes:
// the original reads it once before the store to this+0x76A and again for the final call.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf407.cpp"

namespace {
uint32_t __cdecl StubH(uint32_t id, uint32_t n, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t edxv);
#define STUB(NAME, ID, NARGS, NBYTES)  \
    __declspec(naked) void NAME() {    \
        __asm push edx                 \
        __asm push eax                 \
        __asm push ecx                 \
        __asm lea eax, [esp + 16]      \
        __asm push eax                 \
        __asm push NARGS               \
        __asm push ID                  \
        __asm call StubH               \
        __asm add esp, 24              \
        __asm ret NBYTES               \
    }
STUB(S0, 1000, 2, 8)
STUB(S404, 404, 1, 4)
STUB(S404b, 4040, 1, 4)

void* g_alt = nullptr;
uint32_t Out(uint32_t eaxIn) {
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return eaxIn & 0xFFFFFF00u;
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + lab::ret32() % 255u);
        case 3: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl StubH(uint32_t id, uint32_t /*n*/, const uint32_t* a, uint32_t ecxv, uint32_t eaxv, uint32_t /*edxv*/) {
    if (id == 404 || id == 4040) lab::rec(id, (void*)(uintptr_t)ecxv, a[0], eaxv);
    else lab::rec(id, (void*)(uintptr_t)ecxv, a[0], a[1], eaxv);
    return Out(eaxv);
}
uint32_t __fastcall M613960(void* self, void*, uint32_t a) { lab::rec(0x00613960, self, a); return lab::ret32(); }
uint32_t __fastcall M50A5F0(void* self, uint32_t edx) { lab::rec(0x0050A5F0, self, edx); return lab::ret32(); }
uint32_t __fastcall S203(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(203, self, a, b, c);
    if (lab::ret32() % 3 == 0) lab::putp(self, 0, g_alt);
    return lab::ret32();
}
}

LAB_TEST(0x0050C1E0, 134, ZTRACKLNKHM2_vf407) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0050C1E0;
    lab::CallMocks cm;
    cm.mock(0x00613960, (void*)&M613960);
    cm.mock(0x0050A5F0, (void*)&M50A5F0);
    cm.sites({0x0050C1E8, 0x0050C1F2, 0x0050C1FC, 0x0050C206, 0x0050C253});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objO[0x40];
    lab::MockVT vtS, vtAlt, vtO;
    vtS.set(203, (void*)&S203);
    vtS.set(404, (void*)&S404);
    vtAlt.set(203, (void*)&S203);
    vtAlt.set(404, (void*)&S404b);                                        // a distinct callee: shows whether the final call used the vtable read after the swap
    vtO.set(0, (void*)&S0);
    g_alt = vtAlt.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objO, sizeof objO);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objO, sizeof objO);
        sys.fill(c.rng);
        lab::putp(self, 0, vtS.slot);
        lab::putp(objO, 0, vtO.slot);
        lab::putp(sys.engine, 0xAE0, objO);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTRACKLNKHM2_vf407(self, nullptr); });
    }
}
