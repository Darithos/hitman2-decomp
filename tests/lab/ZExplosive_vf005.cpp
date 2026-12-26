// Differential test: ZExplosive_vf005 (0x00504C90) against the original code. Lab v2: all direct calls are mocked (tests/lab/callmock.h):
//   0x0043BBF0(this, stream)           __thiscall RET 4; scripted EAX: AL == 0 about half of the time (the original then returns the callee's EAX unchanged, upper bytes random)
//   0x0042BE00 / 0x0042BDC0 / 0x0042BD80(stream, value)   __thiscall RET 4 stream writers: log the stream and the pushed value; EVERY one of them sometimes rewrites a random field of
//                                      the object that the original reads LATER (so a field read too early shows up in the log); the full random EAX is returned
//   0x00424310(sys98, ref)             __thiscall RET 4: logs ECX (= the helper object stored at g_pSysInterface+0x98) and the geometry reference
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf). Two different `this` objects and streams: the pointers must follow the arguments. The byte / word fields are driven to 0x00 / 0xFF /
// 0xFFFF boundary values (zero extension into the pushed dword).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZExplosive_vf005.cpp"

namespace {
uint8_t* g_self = nullptr;
const unsigned kFieldOffs[] = {0x18, 0x19, 0x1A, 0x1E, 0x22, 0x26, 0x32, 0x3A, 0x54, 0x36, 0x2E, 0x2A, 0x3E, 0x40};
void Churn() {
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self, kFieldOffs[(r >> 4) % (sizeof kFieldOffs / sizeof kFieldOffs[0])], lab::ret32());
}
uint32_t __fastcall M43BBF0(void* self, void*, void* stream) {
    lab::rec(0x0043BBF0, self, stream);
    const uint32_t r = lab::ret32();
    return (r & 0x10u) ? (r & 0xFFFFFF00u) : (r | 1u);              // AL == 0 (junk above), or AL != 0 (junk above)
}
template <uint32_t ADDR> uint32_t __fastcall MStream(void* stream, void*, uint32_t v) {
    lab::rec(ADDR, stream, v);
    Churn();
    return lab::ret32();
}
}

LAB_TEST(0x00504C90, 221, ZExplosive_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                // RET 4
    const Fn original = (Fn)0x00504C90;
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&M43BBF0);
    cm.mock(0x0042BE00, (void*)&MStream<0x0042BE00>);
    cm.mock(0x0042BDC0, (void*)&MStream<0x0042BDC0>);
    cm.mock(0x0042BD80, (void*)&MStream<0x0042BD80>);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00504C99, 0x00504CAF, 0x00504CBC, 0x00504CC9, 0x00504CD4, 0x00504CDF, 0x00504CEA, 0x00504CF9,
              0x00504D0D, 0x00504D15, 0x00504D20, 0x00504D2B, 0x00504D3A, 0x00504D45, 0x00504D53, 0x00504D61});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x60];
    alignas(16) uint8_t stream[2][0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        sys.fill(c.rng);
        uint8_t* const self = obj[c.rng.u32() & 1];
        g_self = self;
        void* const st = stream[c.rng.u32() & 1];
        if (i & 8) {                                                // byte / word boundary values: must be zero-extended into the pushed dword
            const uint8_t bv = (i & 16) ? 0xFFu : 0u;
            self[0x18] = bv; self[0x19] = (i & 32) ? 0xFFu : 0u; self[0x1A] = (i & 64) ? 0x80u : 0u;
            const uint16_t wv = (i & 16) ? 0xFFFFu : 0x8000u;
            memcpy(self + 0x3E, &wv, 2); memcpy(self + 0x40, &wv, 2);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); },
                  [&] { return h2::impl::ZExplosive_vf005(self, nullptr, st); });
    }
}
