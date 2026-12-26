// Differential test: CHM2ButtonCustom_vf111 (0x00534770) against the original code. Lab v2:
//   0x00534330  direct call, __thiscall(this, src), RET 4 (mocked): result ignored; it sometimes rewrites the five dwords (+0xC4..+0xD4) of both objects and swaps
//               the vtable pointer of `src` between two mock tables (the original reads the vtable AFTER the call), so reading anything early shows up.
//   slot 115    virtual IsKindOf(0x0010042D) on `src`: AL zero (with random upper bits, EAX returned as it is) or non-zero; it also sometimes rewrites the dwords, so
//               the copy must read them AFTER the virtual call. EAX of the function = that result (AL == 0) or the dword read from src+0xCC (copy path).
// The object pairs include aliasing (src == this) and overlapping ones (src = this - 4, src = this + 4): the original copies one dword at a time (load, store,
// load, store...), so the overlap results only match if the order of loads and stores is the same.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2ButtonCustom_vf111.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_src = nullptr;
lab::MockVT g_vtA, g_vtB;

void Scribble(uint32_t k) {
    static const uint32_t offs[] = {0xC4, 0xC8, 0xCC, 0xD0, 0xD4};
    for (int j = 0; j < 5; ++j) {
        if (k & (1u << (j + 8))) lab::put32(g_self, offs[j], lab::ret32());
        if (k & (1u << (j + 16))) lab::put32(g_src, offs[j], lab::ret32());
    }
}
uint32_t __fastcall M534330(void* self, void*, void* src) {
    lab::rec(0x00534330, self, src);
    const uint32_t k = lab::ret32();
    if (k & 1) Scribble(k);
    if (k & 2) lab::putp(g_src, 0, (k & 4) ? g_vtA.slot : g_vtB.slot);
    return lab::ret32();
}
template <unsigned ID> uint32_t __fastcall Slot115(void* self, void*, uint32_t flags) {   // ID = the slot number the mock logs
    lab::rec(ID, self, flags);
    const uint32_t k = lab::ret32();
    if (k & 1) Scribble(k);
    uint32_t r = lab::ret32();
    if (k & 2) r &= 0xFFFFFF00u;                                              // AL == 0 (the upper bits stay random: AL, not EAX, decides)
    else if ((r & 0xFFu) == 0) r |= 1u + ((k >> 24) & 0x7Fu);                // AL != 0
    if (k & 4) r &= 0xFFu;                                                    // upper bits zero: EAX == AL
    return r;
}
} // namespace

LAB_TEST(0x00534770, 98, CHM2ButtonCustom_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                          // RET 4
    const Fn original = (Fn)0x00534770;
    lab::CallMocks cm;
    cm.mock(0x00534330, (void*)&M534330);
    cm.sites({0x00534779});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtA.set(115, (void*)&Slot115<115>);
    g_vtB.set(115, (void*)&Slot115<0x1000 + 115>);                           // the second vtable logs another slot id
    alignas(16) uint8_t mem[2][0x110];
    lab::Scene sc;
    sc.add(mem[0], sizeof mem[0]);
    sc.add(mem[1], sizeof mem[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, mem[0], sizeof mem[0]);
        lab::fill(c.rng, mem[1], sizeof mem[1]);
        switch (i % 6) {
            case 3: g_self = mem[0]; g_src = mem[0]; break;                   // src == this
            case 4: g_self = mem[0] + 4; g_src = mem[0]; break;               // src = this - 4: a forward copy over itself
            case 5: g_self = mem[0]; g_src = mem[0] + 4; break;               // src = this + 4
            default: g_self = mem[0]; g_src = mem[1]; break;                  // two objects
        }
        lab::putp(g_src, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_src); }, [&] { return h2::impl::CHM2ButtonCustom_vf111(g_self, nullptr, g_src); });
    }
}
