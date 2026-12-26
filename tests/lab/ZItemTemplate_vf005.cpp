// Differential test: ZItemTemplate_vf005 (0x00472C10) against the original code. All three direct calls are mocked (tests/lab/callmock.h), all __thiscall RET 4:
//   0x0043F0B0 (this, ar)   0x0042BFF0 (ar, [this+0x70])   0x0042BDC0 (ar, [this+0x5C])
// The first two mocks REWRITE the field the next call reads (this+0x70 / this+0x5C), so an implementation that read a field before the previous call is caught
// (the original re-reads them after each call). EAX: `mov al,1` only writes AL, so bits 8..31 are the last call's (0x0042BDC0) result: compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf005.cpp"

static uint8_t* g_vf005Self = nullptr;                                   // the template object (0x0042BFF0's this is `ar`, not the template)

static uint32_t __fastcall ZItemTemplate_vf005_M43F0B0(void* self, void*, uint32_t ar) {
    lab::rec(0x0043F0B0, self, ar);
    lab::put32(self, 0x70, lab::ret32());                                // changes the value the original reads next
    return lab::ret32();
}
static uint32_t __fastcall ZItemTemplate_vf005_M42BFF0(void* self, void*, uint32_t v) {
    lab::rec(0x0042BFF0, self, v);
    lab::put32(g_vf005Self, 0x5C, lab::ret32());                         // changes the value the original reads next
    return lab::ret32();
}

LAB_TEST(0x00472C10, 43, ZItemTemplate_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00472C10;
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&ZItemTemplate_vf005_M43F0B0);
    cm.mock(0x0042BFF0, (void*)&ZItemTemplate_vf005_M42BFF0);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x00472C19, 0x00472C24, 0x00472C2F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], ar[0x40];
    g_vf005Self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(ar, sizeof ar);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, ar, sizeof ar);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ar); }, [&] { return h2::impl::ZItemTemplate_vf005(self, nullptr, ar); });
    }
}
