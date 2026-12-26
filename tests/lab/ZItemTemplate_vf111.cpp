// Differential test: ZItemTemplate_vf111 (0x00472C80) against the original code. The direct call 0x0043F960 is mocked; slot 115 of obj's vtable is a mock whose
// result has AL == 0 about half of the time, with random junk in bits 8..31 (EAX must be that full value on that path; on the other path EAX = obj->0x78).
// The 0x0043F960 mock rewrites some of obj's fields (the copy must read them after it).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf111.cpp"

namespace {
uint8_t* g_obj = nullptr;
// 0x0043F960: base-class part, __thiscall, one stack argument; rewrites a random dword of obj sometimes
uint32_t __fastcall Base43F960(void* self, void*, void* obj) {
    lab::rec(0x0043F960, self, obj);
    if (lab::ret32() & 1) {
        const uint32_t k = lab::ret32() % 8;
        static const uint32_t offs[8] = {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x78, 0x70, 0x74};
        lab::put32(g_obj, offs[k], lab::ret32());
    }
    return lab::ret32();
}
// obj->vf115(0x1007D3): only AL matters to the caller; bits 8..31 are junk
uint32_t __fastcall Slot115(void* self, void*, uint32_t arg) {
    lab::rec(115, self, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : (r & 0xFFFFFF00u);
}
} // namespace

LAB_TEST(0x00472C80, 74, ZItemTemplate_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472C80;
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&Base43F960);
    cm.sites({0x00472C89});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&Slot115);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    g_obj = obj;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZItemTemplate_vf111(self, nullptr, obj); });
    }
}
