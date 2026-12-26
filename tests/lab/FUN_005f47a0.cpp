// Differential test: FUN_005f47a0 (0x005F47A0) against the original code (__thiscall, no argument, plain RET). obj = [this+0x63CA] is a mock COM object: its vtable slot 4 (GetCurrentPosition)
// is a mock with the COM convention (ECX = the vtable pointer, three stack arguments: obj and two DWORD out-pointers: RET 12 = a __fastcall mock with three stack arguments). The mock logs ECX
// and obj (the out-pointers are the callers' stack slots, so their ADDRESSES are not logged), writes random dwords through both pointers and returns 0 or a random non-zero HRESULT.
// The function returns the first out dword, read back from its frame after the (mocked) error logger 0x005FC2E0 (register convention: ECX = HRESULT, EDX = 0x0069D9D0, plain RET; mocked at
// its call site, it logs both registers). EAX = that dword, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f47a0.cpp"

namespace {
uint32_t __fastcall MGetPos(void* ecx, void*, void* obj, uint32_t* p0, uint32_t* p1) {
    lab::rec(4, ecx, obj);
    *p0 = lab::ret32();
    *p1 = lab::ret32();
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall MLog(uint32_t hr, uint32_t str) {
    lab::rec(0x005FC2E0, (void*)(uintptr_t)hr, str);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005F47A0, 49, FUN_005f47a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F47A0;
    lab::CallMocks cm;
    cm.mock(0x005FC2E0, (void*)&MLog);
    cm.sites({0x005F47C4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&MGetPos);
    static uint8_t self[0x63F0];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x63CA, obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f47a0(self, nullptr); });
    }
}
