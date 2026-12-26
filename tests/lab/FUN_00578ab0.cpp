// Differential test: FUN_00578ab0 (0x00578AB0; thiscall, two stack arguments (pos, pointer to the value), RET 8): MSVC 6 std::vector<T*>::insert. The vector object holds first / last / end dwords (+0 / +4 / +8)
// pointing into a 64-dword arena (the first element at arena+32 bytes). Cases: room left (shift path, every insert position incl. the end: counter results 0 and negative), full (grow path: allocator
// 0x005C9380 = __thiscall, ECX ignored by the real code but logged, ONE stack argument, returns the new buffer; for the EMPTY vector the allocator sometimes returns 0: the original then skips every store),
// and 0x005C93B0 (RET 8: pointer, bytes): a NAKED pass-through mock that sometimes returns its entry EAX unchanged (= bytes in the original) / only AL written / a random EAX.
// Not driven: the null-last case and a doubled size of 0 (needs a wrapped pointer difference).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00578ab0.cpp"

namespace {
alignas(16) uint32_t g_arena_578ab0[64];
alignas(16) uint32_t g_new_578ab0[64];
alignas(16) uint8_t g_self_578ab0[0x20];
alignas(16) uint32_t g_val_578ab0[2];
uint32_t g_out_578ab0 = 0;
bool g_nullAlloc_578ab0 = false;

uint32_t __fastcall MAlloc_578ab0(void* self, void*, uint32_t bytes) {
    lab::rec(0x005C9380, self, bytes);
    return g_nullAlloc_578ab0 ? 0u : (uint32_t)(uintptr_t)g_new_578ab0;
}
void __cdecl HDealloc_578ab0(void* ecxIn, uint32_t eaxIn, uint32_t ptr, uint32_t bytes) {
    lab::rec(0x005C93B0, ecxIn, ptr, bytes);
    switch (lab::ret32() % 3) {
        case 0: g_out_578ab0 = eaxIn; break;
        case 1: g_out_578ab0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_578ab0 = lab::ret32(); break;
    }
}
__declspec(naked) void MDealloc_578ab0() {       // thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HDealloc_578ab0
        add  esp, 16
        mov  eax, dword ptr [g_out_578ab0]
        ret  8
    }
}
} // namespace

LAB_TEST(0x00578AB0, 265, FUN_00578ab0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const uint32_t*);
    const Fn original = (Fn)0x00578AB0;
    lab::CallMocks cm;
    cm.mock(0x005C9380, (void*)&MAlloc_578ab0);
    cm.mock(0x005C93B0, (void*)&MDealloc_578ab0);
    cm.sites({0x00578B33, 0x00578BA1});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    lab::Scene sc;
    sc.add(g_self_578ab0, sizeof g_self_578ab0);
    sc.add(g_arena_578ab0, sizeof g_arena_578ab0);
    sc.add(g_new_578ab0, sizeof g_new_578ab0);
    sc.add(g_val_578ab0, sizeof g_val_578ab0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_578ab0, sizeof g_self_578ab0);
        lab::fill(c.rng, g_arena_578ab0, sizeof g_arena_578ab0);
        lab::fill(c.rng, g_new_578ab0, sizeof g_new_578ab0);
        lab::fill(c.rng, g_val_578ab0, sizeof g_val_578ab0);
        const uint32_t size = c.rng.below(7);
        const uint32_t first = (uint32_t)(uintptr_t)&g_arena_578ab0[8];
        const uint32_t last = first + 4 * size;
        const bool room = c.rng.coin();
        const uint32_t end = room ? last + 4 * (1 + c.rng.below(3)) : last;
        lab::put32(g_self_578ab0, 0, first);
        lab::put32(g_self_578ab0, 4, last);
        lab::put32(g_self_578ab0, 8, end);
        const uint32_t pos = first + 4 * c.rng.below(size + 1);
        g_nullAlloc_578ab0 = !room && size == 0 && c.rng.coin();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_578ab0, pos, g_val_578ab0); }, [&] { return h2::impl::FUN_00578ab0(g_self_578ab0, nullptr, pos, g_val_578ab0); });
    }
}
