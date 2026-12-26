// Differential test: FUN_004d60f0 (0x004D60F0) against the original code. __thiscall, RET 4. The flag word at +8 loses bit 0x40 BEFORE the first call (the mock of 0x004D5EB0 reads the flag
// word and logs it). Mocked direct calls: 0x004D5EB0 (this, reader; RET 4), 0x0042BDE0 twice (reader, this+0x7B / this+0x7F; RET 4) and 0x0042BE20 (reader, this+0x83; RET 4); the three
// reader methods end `mov eax,esi`, so MockU32. EAX = (last result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d60f0.cpp"

namespace {
uint32_t __fastcall M5EB0(void* self, void*, void* reader) {
    uint32_t flags;
    std::memcpy(&flags, static_cast<uint8_t*>(self) + 8, 4);
    lab::rec(0x004D5EB0, self, reader, flags);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D60F0, 61, FUN_004d60f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D60F0;
    lab::CallMocks cm;
    cm.mock(0x004D5EB0, (void*)&M5EB0);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x0042BE20, (void*)&lab::MockU32<0x0042BE20, uint32_t>::fn);
    cm.sites({0x004D60FD, 0x004D6108, 0x004D6116, 0x004D6121});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t reader[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(reader, sizeof reader);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, reader, sizeof reader);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, reader); }, [&] { return h2::impl::FUN_004d60f0(self, nullptr, reader); });
    }
}
