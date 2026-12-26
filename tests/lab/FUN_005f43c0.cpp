// Differential test: FUN_005f43c0 (0x005F43C0) against the original code (__thiscall, no argument, plain RET). obj = [this+0xA274] is a mock COM object: its vtable slot 4 (GetCaps) is a mock
// with the COM convention (ECX = the vtable pointer, two stack arguments obj and the 0x60-byte caps buffer: RET 8 = a __fastcall mock with two stack arguments). The mock logs ECX, obj and the
// first dword of the buffer (the dwSize the caller stored: 0x60; buffer ADDRESSES are not logged, they differ between the two runs), then WRITES THE WHOLE 0x60 BYTES (R2: a local buffer smaller
// than the original's frame would overflow into the saved registers and fail the register check), and returns 0 or a random non-zero HRESULT. On failure the error logger 0x005FC2E0
// (register convention: ECX = HRESULT, EDX = the address 0x0069D828, plain RET) is mocked at its call site: it logs both registers and returns a random full EAX. EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f43c0.cpp"

namespace {
uint32_t __fastcall MGetCaps(void* ecx, void*, void* obj, void* buf) {
    lab::rec(4, ecx, obj, lab::get32(buf, 0));
    uint8_t* b = static_cast<uint8_t*>(buf);
    for (int i = 0; i < 0x60; i += 4) lab::put32(b, i, lab::ret32());
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall MLog(uint32_t hr, uint32_t str) {
    lab::rec(0x005FC2E0, (void*)(uintptr_t)hr, str);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F43C0, 48, FUN_005f43c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F43C0;
    lab::CallMocks cm;
    cm.mock(0x005FC2E0, (void*)&MLog);
    cm.sites({0x005F43E7});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&MGetCaps);
    static uint8_t self[0xA290];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0xA274, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f43c0(self, nullptr); });
    }
}
