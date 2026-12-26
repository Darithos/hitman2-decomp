// Differential test: ZItem_vf006 (0x00473660) against the original code. All nine direct calls are mocked (tests/lab/callmock.h); every mock logs its `this` (the chained
// previous result: random 32-bit values, so passing the wrong ECX shows up) and its argument, and half of them rewrite one of this->0x5C..0x78: the original reads the
// dwords of a group BEFORE the group's first call, which a reimplementation reading at another time would get wrong.
// The 0x0042BDE0 mock gets pointers to this->0x60/0x64/0x68 and to the original's own stack argument slot (initial content = the loader pointer): it logs where the pointer
// points (offset in this, or "not in this") and the dword that is there, then writes a new dword most of the time (the slot case: sometimes not, then the initial value
// ends up in this->0x5C).
// EAX is compared in full: bits 8..31 are the last 0x0042BFF0 mock result, AL = 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItem_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
void Scribble() {
    static const uint32_t offs[8] = {0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x74, 0x78};
    if (lab::ret32() & 1) {
        const uint32_t k = lab::ret32() % 8;
        lab::put32(g_self, offs[k], lab::ret32());
    }
}
template <uint32_t ADDR> uint32_t __fastcall Op(void* self, void*, uint32_t v) {      // __thiscall, one stack argument, result = `this` of the next chained call
    lab::rec(ADDR, self, v);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall Base43F130(void* self, void*, void* loader) {
    lab::rec(0x0043F130, self, loader);
    Scribble();
    return lab::ret32();
}
uint32_t __fastcall Read42BDE0(void* self, void*, uint32_t* p) {
    const uint8_t* b = reinterpret_cast<const uint8_t*>(p);
    const uint32_t where = (b >= g_self && b < g_self + 0x80) ? (uint32_t)(b - g_self) : 0xFFFFFFFFu;
    lab::rec(0x0042BDE0, self, where, *p);
    if (where != 0xFFFFFFFFu || (lab::ret32() & 3)) *p = lab::ret32();
    Scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00473660, 117, ZItem_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00473660;
    lab::CallMocks cm;
    cm.mock(0x0043F130, (void*)&Base43F130);
    cm.mock(0x0042BDE0, (void*)&Read42BDE0);
    cm.mock(0x0042C010, (void*)&Op<0x0042C010>);
    cm.mock(0x0042BFF0, (void*)&Op<0x0042BFF0>);
    cm.sites({0x00473669, 0x00473681, 0x00473688, 0x0047368F, 0x00473696, 0x004736AC, 0x004736B3, 0x004736C2, 0x004736C9});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, loader); }, [&] { return h2::impl::ZItem_vf006(self, nullptr, loader); });
    }
}
