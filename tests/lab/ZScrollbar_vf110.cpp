// Differential test: ZScrollbar_vf110 (0x004BFDA0) against the original code. Lab v2: all five direct callees are mocked:
//   0x004BEFD0 (__thiscall, one stack arg) base read, result ignored
//   0x005C0240 / 0x005C0460 (__thiscall on the stream, (int* dest, count), RET 8): the stream reader. The mock logs the stream and the count and the dest ONLY as a tag (an offset inside the
//       scrollbar object, or a constant for an address on the callee-less stack: the first int is read into the function's own ARGUMENT SLOT), then writes a scripted int into dest:
//       0, a random value, a small value, or NOTHING (the real reader leaves dest alone when the record has the wrong type; then the original's slot still holds the stream pointer)
//   0x005BF900 (__thiscall, no stack arg) result ignored.
// EAX is a full 0/1 (`xor eax,eax ; setz al`), compared in full against a uint32_t; the stream pointer is sometimes 0 so that the "reader wrote nothing" case also gives 1.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_vf110.cpp"

namespace {
uint8_t* g_blk = nullptr;
uint32_t tagDest(const void* d) {
    const uint8_t* p = static_cast<const uint8_t*>(d);
    return (p >= g_blk && p < g_blk + 0xD0) ? static_cast<uint32_t>(p - g_blk) : 0xFFFFFFFFu;
}
void logFields() { lab::g_env.log.push_back(lab::get32(g_blk, 0xA4)); }        // +0xA4 is stored only AFTER the last callee (0x005BF900) returned
uint32_t __fastcall M5BF900(void* self, void*) {
    lab::rec(0x005BF900, self);
    logFields();
    return lab::ret32();
}
template <uint32_t SLOT> uint32_t __fastcall MockRead(void* self, void*, void* dest, uint32_t count) {
    lab::rec(SLOT, self, tagDest(dest), count);
    logFields();
    int32_t* d = static_cast<int32_t*>(dest);
    switch (lab::ret32() & 3) {
        case 0: *d = 0; break;
        case 1: *d = static_cast<int32_t>(lab::ret32()); break;
        case 2: break;                                                         // wrote nothing
        default: *d = static_cast<int32_t>(lab::ret32() & 7); break;
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BFDA0, 89, ZScrollbar_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BFDA0;
    lab::CallMocks cm;
    cm.mock(0x004BEFD0, (void*)&lab::MockU32<0x004BEFD0, uint32_t>::fn);
    cm.mock(0x005C0240, (void*)&MockRead<0x005C0240>);
    cm.mock(0x005C0460, (void*)&MockRead<0x005C0460>);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x004BFDA9, 0x004BFDB7, 0x004BFDC7, 0x004BFDD7, 0x004BFDDE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    g_blk = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (c.rng.below(4) == 0) ? nullptr : reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // never dereferenced (all readers are mocks)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZScrollbar_vf110(self, nullptr, stream); });
    }
    g_blk = nullptr;
}
