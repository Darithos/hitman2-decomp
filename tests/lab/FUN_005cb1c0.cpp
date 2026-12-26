// Differential test: FUN_005cb1c0 (0x005CB1C0) against the original code. __thiscall, two stack args (RET 8): a chunk header h and a key.
// h lives in a 0x400-byte buffer: flags h[1] (bit 31 set or not, bit 30 chooses the first-child offset h + 0x14 + 4*h[4]), child count h[3] (-1..5); a chain of children, each
// [id, size|type bits, off, n3, n4], the step (size & 0x3FFFFFFF) 0x14..0x3C. The key equals one child's id (or none); keys 0x100000..0x100003 and random. The found child's type
// (top two bits) and length are driven to every case (len 0: v == 8 / off == size).
// Allocator: global 0x006A8C58 (through the .rdata dword 0x006643CC) = a mock object (slot 1, 1 arg, logs ECX/arg/entry EAX, returns the descriptor block) or null (then the CRT
// malloc 0x005A0D7B, cdecl 1 arg, is mocked; it ignores ECX: `push [0x6B6768] ; push [esp+8] ; call 0x5A0D8D ; pop ; pop ; ret`). The member object at this+0xC: slot 1 (1 arg),
// a naked pass-through mock that logs its entry EAX and returns it / AL only / a new value. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005cb1c0.cpp"

namespace {
alignas(16) uint8_t TCB1C0_self[0x20], TCB1C0_buf[0x400], TCB1C0_d[0x20], TCB1C0_alloc[0x10];
uint32_t __cdecl TCB1C0_H(uint32_t id, uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(id, ecxIn, a, eaxIn);
    if (id == 0xA1u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(TCB1C0_d));
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void TCB1C0_Alloc1() { __asm { push dword ptr [esp + 4]
                                                 push ecx
                                                 push eax
                                                 push 0xA1
                                                 call TCB1C0_H
                                                 add  esp, 16
                                                 ret  4 } }
__declspec(naked) void TCB1C0_Mem1() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               push 0xB1
                                               call TCB1C0_H
                                               add  esp, 16
                                               ret  4 } }
void* __cdecl TCB1C0_Malloc(uint32_t n) {
    lab::rec(0x005A0D7Bu, nullptr, n);
    return TCB1C0_d;
}
} // namespace

LAB_TEST(0x005CB1C0, 321, FUN_005cb1c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005CB1C0;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&TCB1C0_Malloc);
    cm.sites({0x005CB2CA});
    if (!cm.ok()) c.fail("call mock setup failed");
    static lab::MockVT avt, mvt;
    avt.set(1, (void*)&TCB1C0_Alloc1);
    mvt.set(1, (void*)&TCB1C0_Mem1);
    lab::Scene sc;
    sc.add(TCB1C0_self, sizeof TCB1C0_self);
    sc.add(TCB1C0_buf, sizeof TCB1C0_buf);
    sc.add(TCB1C0_d, sizeof TCB1C0_d);
    sc.add(TCB1C0_alloc, sizeof TCB1C0_alloc);
    sc.globalPtr(0x006A8C58, TCB1C0_alloc, 0);
    uint8_t* const h = TCB1C0_buf;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, TCB1C0_self, sizeof TCB1C0_self);
        lab::fill(c.rng, TCB1C0_buf, sizeof TCB1C0_buf);
        lab::fill(c.rng, TCB1C0_d, sizeof TCB1C0_d);
        lab::fill(c.rng, TCB1C0_alloc, sizeof TCB1C0_alloc);
        lab::putp(TCB1C0_self, 0xc, mvt.slot);
        lab::putp(TCB1C0_alloc, 0, avt.slot);
        if (c.rng.below(3) == 0) sc.globalPtr(0x006A8C58, nullptr, 0); else sc.globalPtr(0x006A8C58, TCB1C0_alloc, 0);
        uint32_t f = c.rng.u32() & 0x3FFFFFFFu;
        if (c.rng.below(8) != 0) f |= 0x80000000u;
        if (c.rng.below(2) == 0) f |= 0x40000000u;
        lab::put32(h, 4, f);
        const uint32_t h4 = c.rng.below(4);
        lab::put32(h, 0x10, h4);
        const int32_t n = (int32_t)c.rng.below(7) - 1;
        lab::put32(h, 0xc, (uint32_t)n);
        uint8_t* p = (f & 0x40000000u) ? h + 0x14 + 4 * h4 : h + 0x10;
        const uint32_t keys[6] = {0x100001u, 0x100002u, 0x100000u, 0x100003u, 0x00100001u, c.rng.u32()};
        uint32_t key = keys[c.rng.below(6)];
        if (c.rng.below(8) == 0) key = c.rng.u32();
        const int hit = (n > 0 && c.rng.below(6) != 0) ? (int)c.rng.below((uint32_t)n) : -1;
        for (int k = 0; k < (n > 0 ? n : 0); ++k) {
            const uint32_t step = 0x14u + 4u * c.rng.below(11);
            lab::put32(p, 0, k == hit ? key : (key ^ (1u + c.rng.below(0xFF))));
            const uint32_t type = c.rng.below(4) << 30;
            uint32_t v = type | step;
            uint32_t off = c.rng.below(0x40);
            if (k == hit) {
                const uint32_t m = c.rng.below(4);
                if (m == 0 && type == 0) v = 8;                         // small chunk of length 0
                if (m == 1 && type != 0) off = step;                     // big chunk of length 0
            }
            lab::put32(p, 4, v);
            lab::put32(p, 8, off);
            p += step;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(TCB1C0_self, h, key); }, [&] { return h2::impl::FUN_005cb1c0(TCB1C0_self, nullptr, h, key); });
    }
}
