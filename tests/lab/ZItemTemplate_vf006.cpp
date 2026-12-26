// Differential test: ZItemTemplate_vf006 (0x00472C40) against the original code. The three direct calls are mocked (tests/lab/callmock.h).
// The 0x0042BDE0 mock gets a pointer to the original's own stack argument slot: it logs the dword that is there (must be the loader pointer, the slot's initial
// value), writes a new dword into it most of the time and sometimes leaves it alone (then the reimplementation's initial value decides what ends up in this->0x5C).
// The 0x0043F130 mock rewrites this->0x70 half of the time: the value passed to the next call must be the one read AFTER it.
// EAX is compared in full: bits 8..31 are the last mock's scripted result, AL = 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
// 0x0043F130: base-class load, __thiscall, one stack argument; changes this->0x70 sometimes
uint32_t __fastcall Base43F130(void* self, void*, void* loader) {
    lab::rec(0x0043F130, self, loader);
    if (lab::ret32() & 1) lab::put32(g_self, 0x70, lab::ret32());
    return lab::ret32();
}
// 0x0042BDE0: operator>>(ZLoadGame*, int*): __thiscall, one stack argument (a pointer to the dword to fill)
uint32_t __fastcall Read42BDE0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self, *p);
    if (lab::ret32() & 3) *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00472C40, 51, ZItemTemplate_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472C40;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&Base43F130);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&Read42BDE0);
    cm.sites({0x00472C49, 0x00472C54, 0x00472C60});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t loader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(loader, sizeof loader);
    g_self = self;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, loader, sizeof loader);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, loader); }, [&] { return h2::impl::ZItemTemplate_vf006(self, nullptr, loader); });
    }
}
