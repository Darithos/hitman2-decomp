// Differential test: STRREFTAB_RunDelRef (0x005AFF00) against the original code. thiscall, one stack argument, RET 4. EAX = the result of the final call 0x005AE3B0.
// Mocks (all NAKED pass-throughs that sometimes return their entry EAX, because the originals' EAX reaches the next call / the return): slot 24 (0x60, result dereferenced),
// the allocator's slot 3 (global 0x006A8C58 through the .rdata constant 0x006643CC) or, when that global is null, the CRT free 0x005A0D12 (cdecl, site 0x005AFF51), and
// the final thiscall 0x005AE3B0 (RET 4, sites 0x005AFF47 / 0x005AFF5C). The Ref record a1 is driven through both index paths (nonnegative / negative) and the count <= 0 path.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/STRREFTAB_RunDelRef.cpp"

namespace {
alignas(16) uint8_t sth_rd_obj[0x10];
uint32_t __fastcall sth_rd_H(uint32_t id, void* self, uint32_t a, uint32_t eaxIn) {
    lab::rec(id, self, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    if (id == 24) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sth_rd_obj));
    return lab::ret32();
}
__declspec(naked) void sth_rd_Slot24() {
    __asm {
        mov  edx, ecx
        mov  ecx, 24
        push eax
        push dword ptr [esp + 8]
        call sth_rd_H
        ret  4
    }
}
__declspec(naked) void sth_rd_Slot3() {
    __asm {
        mov  edx, ecx
        mov  ecx, 3
        push eax
        push dword ptr [esp + 8]
        call sth_rd_H
        ret  4
    }
}
__declspec(naked) void sth_rd_Final() {
    __asm {
        mov  edx, ecx
        mov  ecx, 0x5AE3B0
        push eax
        push dword ptr [esp + 8]
        call sth_rd_H
        ret  4
    }
}
__declspec(naked) void sth_rd_Free() {
    __asm {
        xor  edx, edx
        mov  ecx, 0x5A0D12
        push eax
        push dword ptr [esp + 8]
        call sth_rd_H
        ret
    }
}
} // namespace

LAB_TEST(0x005AFF00, 102, STRREFTAB_RunDelRef) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AFF00;
    lab::CallMocks cm;
    cm.mock(0x005AE3B0, (void*)&sth_rd_Final);
    cm.mock(0x005A0D12, (void*)&sth_rd_Free);
    cm.sites({0x005AFF47, 0x005AFF51, 0x005AFF5C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(24, (void*)&sth_rd_Slot24);
    lab::MockVT avt;
    avt.set(3, (void*)&sth_rd_Slot3);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t a1[0x20];
    alignas(16) uint8_t p1[0x80];
    alignas(16) uint8_t p2[0x80];
    alignas(16) uint8_t alloc[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(a1, sizeof a1);
    sc.add(p1, sizeof p1);
    sc.add(p2, sizeof p2);
    sc.add(sth_rd_obj, sizeof sth_rd_obj);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, a1, sizeof a1);
        lab::fill(c.rng, p1, sizeof p1);
        lab::fill(c.rng, p2, sizeof p2);
        lab::fill(c.rng, sth_rd_obj, sizeof sth_rd_obj);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(self, 0, vt.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(a1, 0, p1);
        lab::putp(p1, 0, p2);
        const uint32_t d = c.rng.below(8);
        lab::put32(self, 0x18, d);
        lab::put32(self, 0x10, d + c.rng.below(8));
        lab::put32(a1, 4, c.rng.coin() ? d + c.rng.below(8) : d - 1u - c.rng.below(4));
        const uint32_t m = c.rng.below(4);
        lab::put32(a1, 8, m == 0 ? 0u : m == 1 ? 0xFFFFFFF0u : 1u + c.rng.below(100));
        if (c.rng.coin()) sc.globalPtr(0x006A8C58, alloc, sizeof alloc); else sc.globalPtr(0x006A8C58, nullptr, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::STRREFTAB_RunDelRef(self, nullptr, a1); });
    }
}
