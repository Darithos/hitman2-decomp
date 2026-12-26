// Differential test: ZConditionList_vf158 (0x0046BB20) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; helper = sys+0x98).
// The list object at this->0x18 has a mock vtable: slot 18 (+0x48, rewind: writes a marker into the cursor cell and restarts the script) and slot 21 (+0x54, next: logs the content of
// the cursor cell, writes the next marker, returns the next scripted entry or 0). The cursor is a stack cell of each side (addresses differ), so the mocks log its CONTENT: a
// reimplementation that passes a different cell to the two calls would see garbage. Both are naked mocks that sometimes return their ENTRY EAX unchanged (the vtable pointer):
// the original then continues with ESI = the vtable pointer (first call) or the cursor address (later calls), which only a reimplementation that preloads EAX like the original reproduces.
// Direct calls mocked: 0x00424330 (GeomRefToPtr: null or one of two objects), 0x005B2020 (wildcard match, register call ECX/EDX, plain RET, 25 % zero = match). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf158.cpp"

namespace {
struct Iter { uint32_t k = 0, n = 0, pass = 0; uint8_t* nodes = nullptr; } g_it;
uint32_t __cdecl HRewind(void* ecxv, uint32_t, uint32_t id, uint32_t cur) {
    lab::rec(id, ecxv);
    g_it.k = 0;
    g_it.pass = 0;
    *reinterpret_cast<uint32_t*>(cur) = 0xAA000000u;
    return lab::ret32();
}
uint32_t __cdecl HNext(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t cur) {
    uint32_t* const cell = reinterpret_cast<uint32_t*>(cur);
    lab::rec(id, ecxv, *cell, eaxIn == cur ? 1u : 0u, eaxIn == *reinterpret_cast<uint32_t*>(ecxv) ? 1u : 0u);   // entry EAX = the cursor address / the vtable pointer
    *cell = 0xAA000000u + 0x100u * (g_it.k + 1);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0 && g_it.pass < 2) { ++g_it.pass; ++g_it.k; return eaxIn; }          // returns without writing EAX
    if (g_it.k < g_it.n) return (uint32_t)(uintptr_t)(g_it.nodes + 16 * g_it.k++);
    ++g_it.k;
    return 0;
}
__declspec(naked) void MRewind() { __asm { push dword ptr [esp + 4]
                                           push 18
                                           push eax
                                           push ecx
                                           call HRewind
                                           add  esp, 16
                                           ret  4 } }
__declspec(naked) void MNext() { __asm { push dword ptr [esp + 4]
                                         push 21
                                         push eax
                                         push ecx
                                         call HNext
                                         add  esp, 16
                                         ret  4 } }
uint32_t __fastcall M5B2020(uint32_t a, uint32_t b) {                // ECX = candidate name, EDX = pattern
    lab::rec(0x005B2020, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) ? r : 0u;
}
} // namespace

LAB_TEST(0x0046BB20, 129, ZConditionList_vf158) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0046BB20;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x0046BB5F, 0x0046BB6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], listObj[0x40], nodes[6][16], objs[2][0x20];
    lab::MockVT vtList;
    vtList.set(18, (void*)&MRewind);
    vtList.set(21, (void*)&MNext);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(listObj, sizeof listObj);
    sc.add(nodes, sizeof nodes);
    sc.add(objs, sizeof objs);
    sys.declare(sc);
    lab::g_retPtrs = {nullptr, objs[0], objs[1]};
    g_it.nodes = &nodes[0][0];
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, listObj, sizeof listObj);
        lab::fill(c.rng, nodes, sizeof nodes);
        lab::fill(c.rng, objs, sizeof objs);
        sys.fill(c.rng);
        lab::putp(listObj, 0, vtList.slot);
        lab::putp(self, 0x18, c.rng.below(8) ? (void*)listObj : nullptr);
        g_it.n = c.rng.below(5);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ZConditionList_vf158(self, nullptr, name); });
    }
    lab::g_retPtrs.clear();
}
