// Differential test: ZAllocMany_vf111 (0x0045FF50) against the original code.
//   0x0043F960  direct call, __thiscall(this, other), one stack dword: mocked, result ignored by the original
//   other.vf115(0x1000CA)  virtual: mocked to return a full EAX whose AL is 0, 1, 0x80, 0xFF or random and whose bits 8..31 are random (the real callee, 0x0043E880, returns
//               0 or (node & 0xFFFFFF00) | 1). The original tests only AL (test al,al) and returns the whole EAX unchanged: both are compared.
// other+0x5C is copied to this+0x5C only when AL != 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZAllocMany_vf111.cpp"

namespace {
uint32_t __fastcall ZAllocMany_vf111_Slot115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    const uint32_t upper = lab::ret32() & 0xFFFFFF00u;                              // random bits 8..31 (like the node pointer the real callee leaves there)
    switch (r % 8) {
        case 0:  return 0u;                                                          // the real "not found" result: the whole EAX is 0
        case 1:  return upper;                                                       // AL = 0 with non-zero upper bits: only AL may decide
        case 2: case 3: return upper | 1u;                                           // the real "found" result
        case 4:  return upper | 0x80u;                                               // AL non-zero with bit 0 clear
        case 5:  return upper | 0xFFu;
        default: return upper | ((r >> 8) & 0xFFu);                                  // any AL
    }
}
}

LAB_TEST(0x0045FF50, 44, ZAllocMany_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                               // RET 4
    const Fn original = (Fn)0x0045FF50;
    lab::MockVT vt;
    vt.set(115, (void*)&ZAllocMany_vf111_Slot115);
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&lab::MockU32<0x0043F960, uint32_t>::fn);
    cm.sites({0x0045FF59});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t other[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(other, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZAllocMany_vf111(self, nullptr, other); });
    }
}
