// Differential test: ZHM2SniperCamera_vf110 (0x004F3470) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h) and vtable slot 136 gets a mock.
//   0x004300F0  __thiscall(this, stream), result ignored
//   0x005C0240  __thiscall on the stream (stream, int* dest, count): the mock writes a scripted int into dest (this+0x1EC), the pointer and count are logged
//   0x005BF900  __thiscall(stream), no stack args
//   slot 136    __thiscall(rect*): logs the four dwords of the rect at entry (they must be 0,0,1.0f,1.0f), then overwrites ALL 16 bytes of the caller's frame region (R2: a smaller
//               local would corrupt the stack) and rewrites this->0x14 with a scripted value, so a stale (not re-read) this->0x14 shows up in the post-state.
// The original returns a full `mov eax,5`: the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2SniperCamera_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __fastcall M5C0240(void* self, void*, void* dest, uint32_t count) {
    lab::rec(0x005C0240, self, dest, count);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M136(void* self, void*, uint32_t* rect) {
    lab::rec(136, self);
    for (int i = 0; i < 4; ++i) lab::g_env.log.push_back(rect[i]);          // the argument rect must hold 0, 0, 1.0f, 1.0f
    for (int i = 0; i < 4; ++i) rect[i] = lab::ret32();                     // scribble over the whole 16 byte region
    lab::put32(g_self, 0x14, lab::ret32());                                  // the original re-reads this->0x14 after the call
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004F3470, 118, ZHM2SniperCamera_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F3470;
    lab::MockVT vt;
    vt.set(136, (void*)&M136);
    lab::CallMocks cm;
    cm.mock(0x004300F0, (void*)&lab::MockU32<0x004300F0, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.sites({0x004F347C, 0x004F348C, 0x004F3493});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x20];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2SniperCamera_vf110(self, nullptr, stream); });
    }
}
