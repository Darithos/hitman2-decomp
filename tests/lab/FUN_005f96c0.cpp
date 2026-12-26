// Differential test: FUN_005f96c0 (0x005F96C0) against the original code (__thiscall, two stack arguments (stream, head), RET 8): writes the chain length (0x005F9680, __thiscall RET 4, mocked at its
// site 0x005F96CB) with the writer pointed to by the .rdata dword 0x00664434, then the value of every node (this + n*8 + 8: value, next) with the writer in 0x006643DC (`call ebp`).
//   LIMIT: the real writers (pristine 0x0042BDC0: __thiscall(stream, value), RET 4, return the stream) never run: the lab patches the two .rdata dwords (in its private copy of the image) with
//   logging mocks of the same convention that return a random full EAX, and restores them. It checks the receivers, the values, the order, the re-read of `next` after the call and the returned EAX.
//   The chain heads / next links cover 0, 0x80000000 and the wrap-to-zero case of `lea esi,[edi+esi*8+8]` (head or next such that this + n*8 + 8 == 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f96c0.cpp"

namespace {
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t __fastcall S96C0_W1(void* stream, void*, uint32_t v) { lab::rec(0x00664434, stream, v); return lab::ret32(); }
uint32_t __fastcall S96C0_W2(void* stream, void*, uint32_t v) { lab::rec(0x006643DC, stream, v); return lab::ret32(); }
} // namespace

LAB_TEST(0x005F96C0, 92, FUN_005f96c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005F96C0;
    DwordPatch p0(0x00664434, (void*)&S96C0_W1);
    DwordPatch p1(0x006643DC, (void*)&S96C0_W2);
    lab::CallMocks cm;
    cm.mock(0x005F9680, (void*)&lab::MockU32<0x005F9680, uint32_t>::fn);
    cm.sites({0x005F96CB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    const uint32_t wrap = (0u - (uint32_t)(uintptr_t)self - 8u) >> 3;     // this + wrap*8 + 8 == 0 (mod 2^32)
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        for (uint32_t j = 1; j <= 8; ++j) {
            const uint32_t k = c.rng.below(10);
            const uint32_t next = (k < 6 && j < 8) ? j + 1 : k == 6 ? 0u : k == 7 ? 0x80000000u : k == 8 ? wrap : j + 1 > 8 ? 0u : j + 1;
            lab::put32(self, j * 8 + 8 + 4, next);
        }
        const uint32_t h = c.rng.below(12);
        const uint32_t head = h == 0 ? 0u : h == 1 ? 0x80000000u : h == 2 ? wrap : 1u + c.rng.below(8);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream, head); }, [&] { return h2::impl::FUN_005f96c0(self, nullptr, stream, head); });
    }
}
