// Differential test: ZLIST_vf005 (0x00444EA0) against the original code.
//   * 0x0043BBF0 (direct, __thiscall, one stack arg: the base writer) is mocked with AL = 0/1 and random junk in EAX bits 8..31;
//   * the stream object's slots 3 (flag), 4 (bytes: pointer + count), 8 (object) and the child object's slots 6 and 7 are vtable mocks. The slot-4 mock logs the 4 bytes
//     the pointer refers to (the original passes the addresses of its own stack slots), so the values of the child's slot 7 / slot 6 results (written to the stream) are compared;
//   * every mock may rewrite this->0x18 (to another valid child) and this->0x1C (to null / a pointer), so the test fails if a field the original re-reads after a call is
//     cached by the reimplementation;
//   * the final EAX is compared in FULL: `mov al,1` leaves bits 8..31 of the last stream call's result (or the base result on the early return).
//
// EAX at the calls (review fix, eax audit): real stream / child methods can return WITHOUT writing EAX (a bare `ret`, `je ret` on an early exit ...), which hands the caller's EAX
// back. The slot 3, 8 (stream) and slot 7, 6 (child) mocks are NAKED pass-through stubs (the EAX at the call is handed to a handler): about one call in four they return WITHOUT
// touching EAX, one in four write only AL, the rest return a full scripted EAX. The original's EAX at the calls is: the stream vtable pointer (vf3(1)), the vf3(1) result (child
// vf7), the child's vtable pointer (child vf6), the object pointer (vf8 of this->0x1C), 0 (vf3(0) of the final else); all reach the log (a, b) or the compared result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf005.cpp"

namespace {
constexpr int kChildren = 3;
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_stream[0x20];
alignas(16) uint8_t g_child[kChildren][0x20];
alignas(16) uint8_t g_other[0x20];

// A mock may repoint this->0x18 at one of the children (never null: the original dereferences it right after) and this->0x1C at null / a block / junk.
void mutate() {
    const uint32_t m = lab::ret32();
    if ((m & 3) == 0) lab::putp(g_self, 0x18, g_child[(m >> 4) % kChildren]);
    if (((m >> 8) & 3) == 0) {
        const uint32_t k = (m >> 12) % 4;
        lab::put32(g_self, 0x1C, k == 0 ? 0u : k == 1 ? (uint32_t)(uintptr_t)g_other : k == 2 ? (uint32_t)(uintptr_t)g_stream : (m | 1u));
    }
}

// What a real method that may leave EAX alone returns: the caller's EAX (bare ret), the caller's EAX with only AL replaced, or a fully written value.
uint32_t leakOr(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    default: return lab::ret32();
    }
}

uint32_t __cdecl H3(void* self, uint32_t eaxIn, const uint32_t* a) { lab::rec(3, self, a[0]); mutate(); return leakOr(eaxIn); }
uint32_t __cdecl H8(void* self, uint32_t eaxIn, const uint32_t* a) { lab::rec(8, self, a[0]); mutate(); return leakOr(eaxIn); }
uint32_t __cdecl H6(void* self, uint32_t eaxIn) { lab::rec(6, self); mutate(); return leakOr(eaxIn); }
uint32_t __cdecl H7(void* self, uint32_t eaxIn) { lab::rec(7, self); mutate(); return leakOr(eaxIn); }
__declspec(naked) void S3() {              // RET 4: (flag)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H3
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void S8() {              // RET 4: (obj)
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H8
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void C6() {              // RET 0
    __asm {
        push eax
        push ecx
        call H6
        add  esp, 8
        ret
    }
}
__declspec(naked) void C7() {              // RET 0
    __asm {
        push eax
        push ecx
        call H7
        add  esp, 8
        ret
    }
}
uint32_t __fastcall S4(void* self, void*, const void* p, uint32_t n) {
    lab::rec(4, self, n);
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
    mutate();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00444EA0, 163, ZLIST_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00444EA0;
    lab::MockVT vtStream, vtChild;
    vtStream.set(3, (void*)&S3);
    vtStream.set(4, (void*)&S4);
    vtStream.set(8, (void*)&S8);
    vtChild.set(6, (void*)&C6);
    vtChild.set(7, (void*)&C7);
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&lab::MockBool<0x0043BBF0, void*>::fn);
    cm.sites({0x00444EAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_stream, sizeof g_stream);
    for (int i = 0; i < kChildren; ++i) sc.add(g_child[i], sizeof g_child[i]);
    sc.add(g_other, sizeof g_other);
    for (int it = 0; it < 8000; ++it) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        for (int i = 0; i < kChildren; ++i) { lab::fill(c.rng, g_child[i], sizeof g_child[i]); lab::putp(g_child[i], 0, vtChild.slot); }
        lab::fill(c.rng, g_other, sizeof g_other);
        lab::putp(g_stream, 0, vtStream.slot);
        const uint32_t k18 = c.rng.below(5);                        // 0: null child, else one of the children
        lab::putp(g_self, 0x18, k18 == 0 ? nullptr : (void*)g_child[(k18 - 1) % kChildren]);
        const uint32_t k1c = c.rng.below(5);
        lab::put32(g_self, 0x1C, k1c == 0 ? 0u : k1c == 1 ? (uint32_t)(uintptr_t)g_other : c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream); }, [&] { return h2::impl::ZLIST_vf005(g_self, nullptr, g_stream); });
    }
}
