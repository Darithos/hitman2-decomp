// Differential test: ZGEOM_vf116 (0x0043E8B0): `cls = [this+0xC]; if (!([cls+0x23] & mask)) return cls;` (UNALIGNED dword test, EAX = the loaded pointer) else
// r0 = 0x00424310(eng, this) (mocked direct call, ECX = [[0x006A8C64]+0x98], 1 stack argument; sites 0x0043E8CD / 0x0043E8F1), `r = other->vf10(r0)` (+0x28), if (r) return r,
// else `other->vf1(0x00424310(...))` (+0x04); the result of the last virtual call is the return value.
//   * both slots of `other` are NAKED pass-through mocks (__thiscall, RET 4) that log ECX and the argument and answer 0, their ENTRY EAX (= the preceding 0x00424310 result in the original),
//     a random value or the entry EAX with the low byte cleared (a callee that wrote only AL): the full EAX is compared, so the preload of EAX (r0 resp. r1) is what is verified;
//   * `mask` and the class flags are driven to disjoint / overlapping / single-bit-equal cases; the mocked 0x00424310 answers random values (non-leaky in the real exe);
//   * the global pointer 0x006A8C64 (lab::SysIf, engine block at sys+0x98) is read twice in the original (once per GeomPtrToRef call), the mock logs ECX = the engine block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf116.cpp"

namespace {
uint32_t __cdecl H10(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(10u, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return 0u;
    case 1: return eaxIn;
    case 2: return lab::ret32() | 1u;
    default: return eaxIn & 0xFFFFFF00u;
    }
}
__declspec(naked) void Mock10() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H10
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(1u, self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0043E8B0, 82, ZGEOM_vf116) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x0043E8B0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0043E8CD, 0x0043E8F1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    for (lab::MockVT* v : {&vtA, &vtB}) { v->set(10, (void*)&Mock10); v->set(1, (void*)&Mock1); }
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t cls[0x40];
    alignas(16) uint8_t other[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cls, sizeof cls);
    sc.add(other, sizeof other);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cls, sizeof cls);
        lab::fill(c.rng, other, sizeof other);
        sys.fill(c.rng);
        lab::putp(self, 0xC, cls);
        lab::putp(other, 0, (i & 1) ? vtA.slot : vtB.slot);
        const uint32_t flags = lab::get32(cls, 0x23);
        uint32_t mask;
        switch (c.rng.below(5)) {
        case 0: mask = ~flags; break;                           // disjoint: test -> zero -> early return
        case 1: mask = flags & (0u - flags); break;            // the lowest set bit (zero when flags == 0)
        case 2: mask = 0; break;
        case 3: mask = flags | 1u; if (!(flags & 1u)) { lab::put32(cls, 0x23, flags | 1u); } break;
        default: mask = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other, mask); }, [&] { return h2::impl::ZGEOM_vf116(self, nullptr, other, mask); });
    }
}
