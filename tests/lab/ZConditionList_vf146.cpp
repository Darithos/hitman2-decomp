// Differential test: ZConditionList_vf146 (0x0046C050) against the original code. Lab v2 + global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; helper = sys+0x98).
// The list object at this->0x18 has a mock vtable: slot 18 (+0x48, rewind: writes a marker into cursor cell c1), slot 20 (+0x50, get: logs the content of c1 and whether its ENTRY EAX
// equals the cursor address, writes c1 = non-zero while scripted entries remain, returns a random reference or sometimes its entry EAX unchanged). The objects returned by the mocked
// 0x00424330 have a mock vtable slot 21 (+0x54, next: logs the content of the cell c2 it was given, writes the next marker, 0 after 1..3 calls) and +8 = the first c2 value (zero sometimes).
// The cursors are stack cells of each side (addresses differ), so the mocks log their CONTENT, and the 0x00424330 mock logs a stack address passed as the argument (the entry-EAX
// pass-through of the get mock at the end of the loop body hands the cursor ADDRESS on) as a constant. Full EAX (the count) compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf146.cpp"

namespace {
struct St { uint32_t gets = 0, nElems = 0, nexts = 0, limit = 1; uint32_t lastCur = 0; } g_s;
uint32_t __cdecl HRewind(void* ecxv, uint32_t, uint32_t id, uint32_t cur) {
    lab::rec(id, ecxv);
    g_s.gets = 0;
    g_s.lastCur = cur;
    *reinterpret_cast<uint32_t*>(cur) = 0xBB000000u;
    return lab::ret32();
}
uint32_t __cdecl HGet(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t cur) {
    uint32_t* const cell = reinterpret_cast<uint32_t*>(cur);
    lab::rec(id, ecxv, *cell, eaxIn == cur ? 1u : 0u, eaxIn == *reinterpret_cast<uint32_t*>(ecxv) ? 1u : 0u);   // entry EAX = the cursor address / the vtable pointer
    g_s.lastCur = cur;
    ++g_s.gets;
    *cell = g_s.gets <= g_s.nElems ? 0xBB000000u + 0x100u * g_s.gets : 0u;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                                      // returns without writing EAX
    return lab::ret32();
}
uint32_t __cdecl HNext(void* ecxv, uint32_t, uint32_t id, uint32_t cur) {
    uint32_t* const cell = reinterpret_cast<uint32_t*>(cur);
    lab::rec(id, ecxv, *cell);
    ++g_s.nexts;
    *cell = g_s.nexts < g_s.limit ? 0xCC000000u + g_s.nexts : 0u;
    return lab::ret32();
}
__declspec(naked) void MRewind() { __asm { push dword ptr [esp + 4]
                                           push 18
                                           push eax
                                           push ecx
                                           call HRewind
                                           add  esp, 16
                                           ret  4 } }
__declspec(naked) void MGet() { __asm { push dword ptr [esp + 4]
                                        push 20
                                        push eax
                                        push ecx
                                        call HGet
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void MNext() { __asm { push dword ptr [esp + 4]
                                         push 21
                                         push eax
                                         push ecx
                                         call HNext
                                         add  esp, 16
                                         ret  4 } }
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t arg) {                              // GeomRefToPtr: always one of the two objects (the original dereferences it)
    lab::rec(0x00424330, ecxv, arg == g_s.lastCur ? 0xC0C0C0C0u : arg);                    // the cursor address is a stack address: log it as a constant
    return (uint32_t)(uintptr_t)lab::retPtr();
}
} // namespace

LAB_TEST(0x0046C050, 131, ZConditionList_vf146) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046C050;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0046C08C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], listObj[0x40], objs[2][0x40];
    lab::MockVT vtList, vtObj;
    vtList.set(18, (void*)&MRewind);
    vtList.set(20, (void*)&MGet);
    vtObj.set(21, (void*)&MNext);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(listObj, sizeof listObj);
    sc.add(objs, sizeof objs);
    sys.declare(sc);
    lab::g_retPtrs = {objs[0], objs[1]};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, listObj, sizeof listObj);
        lab::fill(c.rng, objs, sizeof objs);
        sys.fill(c.rng);
        lab::putp(listObj, 0, vtList.slot);
        lab::putp(objs[0], 0, vtObj.slot);
        lab::putp(objs[1], 0, vtObj.slot);
        if (c.rng.coin()) lab::put32(objs[0], 8, 0);                  // c2 == 0: the inner loop is skipped
        if (c.rng.coin()) lab::put32(objs[1], 8, 0);
        lab::putp(self, 0x18, c.rng.below(8) ? (void*)listObj : nullptr);
        g_s.nElems = c.rng.below(4);
        g_s.nexts = 0;
        g_s.limit = 1 + c.rng.below(3);
        lab::Both(c, sc, c.rng.u32(), [&] { g_s.nexts = 0; return original(self); }, [&] { g_s.nexts = 0; return h2::impl::ZConditionList_vf146(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
