// Differential test: FUN_0041b0d0 (0x0041B0D0, __thiscall, three stack arguments (key, pos, len), RET 12, EAX = entryEax / 0 / &array[q1] / q2) against the original code.
//  * this+0x20 = the container object (null in some cases: the original returns the caller's EAX, supplied through lab::EaxThunk).
//  * container vtable: slot 18 (+0x48, one argument = the 12-byte iterator frame, result ignored) and slot 21 (+0x54, same argument, returns the next node or 0). Both write scripted bytes into
//    the frame (logged by the next step: the frame's ADDRESS differs between the two runs, its contents do not). Slot 21 is a naked pass-through mock that sometimes returns its ENTRY EAX
//    (= the vtable pointer, the callee-EAX rule); for that case the vtable block doubles as a node: its dwords 2, 3, 4 (never called slots) hold the node fields.
//  * 0x00619070 (__cdecl, 2 arguments, result tested only) is mocked at 0x0041B114: 0 = match.
// Nodes have {key, -, size, array pointer, stride S}; arrays are 16 dwords; pos / len are random multiples and non-multiples of S so q1 == q2, q2 > q1 + 1 and an exact multiple (no
// remainder fix-up) all occur. S == 0 (a divide fault in the original too) is never driven.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041b0d0.cpp"

namespace {
static uint32_t __cdecl M_619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (r | 1u);
}
static uint32_t __fastcall M_18(void* self, void*, uint32_t* buf) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    return lab::ret32();
}
static uint32_t __cdecl M_21_body(uint32_t entryEax, void* self, uint32_t* buf) {
    const uint32_t vtp = *(const uint32_t*)self;
    const uint32_t cls = entryEax == vtp ? 1u : (entryEax == (uint32_t)(uintptr_t)buf ? 2u : 3u);   // which EAX the caller entered with: vtable pointer / the frame's address / other
    lab::rec(21, self, cls, buf[0], buf[1], buf[2]);
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return cls == 1 ? entryEax : 0u;                      // does not write EAX (only the vtable-pointer case is replayable: a frame address would be dereferenced as a node)
    return (uint32_t)(uintptr_t)lab::retPtr();
}
__declspec(naked) void __fastcall M_21(void* /*self*/, void* /*edx*/, void* /*buf*/) {
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call M_21_body
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0041B0D0, 257, FUN_0041b0d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x0041B0D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M_619070);
    cm.sites({0x0041B114});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x10];
    alignas(16) uint8_t node[3][0x20];
    alignas(16) uint32_t arr[4][16];
    lab::MockVT vt;
    vt.set(18, (void*)&M_18);
    vt.set(21, (void*)&M_21);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(node, sizeof node);
    sc.add(arr, sizeof arr);
    sc.add(vt.slot, sizeof vt.slot);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, node, sizeof node);
        lab::fill(c.rng, arr, sizeof arr);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 0x20, c.rng.below(10) == 0 ? nullptr : (void*)obj);
        static const uint32_t kU[] = {1, 2, 3, 5, 8};
        const uint32_t u = kU[c.rng.below(5)];                                   // stride unit: node strides are u or 2u, so pos / len up to 6u keep every index below 16
        for (int n = 0; n < 4; ++n) {                                           // nodes 0..2 and the vtable-as-node
            const uint32_t S = u * (1 + c.rng.below(2));
            if (n < 3) {
                lab::putp(node[n], 0xC, arr[n]);
                lab::put32(node[n], 0x10, S);
            } else {
                vt.slot[0] = (void*)&lab::TrapSlot;                              // node[0] = the key word: a code pointer, equal for both runs
                vt.slot[2] = (void*)(uintptr_t)c.rng.u32();
                vt.slot[3] = (void*)arr[3];
                vt.slot[4] = (void*)(uintptr_t)S;
            }
        }
        lab::g_retPtrs = {node[0], node[1], node[2], node[0], nullptr, node[1]};
        const uint32_t pos = c.rng.below(6 * u + 1);
        uint32_t len = c.rng.below(6 * u + 1);
        if (c.rng.below(4) == 0) len = (pos / u + 1 + c.rng.below(4)) * u - pos;   // pos + len an exact multiple of u (no remainder fix-up when the stride is u)
        if (c.rng.below(5) == 0) len = c.rng.below(u);                          // short range: q1 == q2 more often
        const uint32_t key = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, pos, len); }, [&] { return h2::impl::FUN_0041b0d0(self, k, key, pos, len); });
    }
}
