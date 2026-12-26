// Differential test: ZLoadGame_Load (0x0042B800) against the original code. Lab v2 + globals 0x006A8C64 (sys, SysIf fixture), 0x006A8C60 (file-system object, pointer) and 0x006A8C88 (error handler pointer).
// Mocked: vf48 of sys (writes the whole 0x80-byte string frame), the cdecl sprintf 0x005A1407 (fills the whole 0x400-byte buffer), 0x005B28D0, 0x005B6D60 (logs the 24-byte descriptor B by value),
// 0x004DFA10 / 0x004029D0 (cdecl), vf12 / vf23 of the file-system object, and the error handler. Real (not mocked): 0x005B3060, 0x005B6B00, 0x005B6B70 and 0x005B6B20 (whose EAX is returned).
// The INT3 branch (0x006A8C88 == 0) is driven: a vectored handler steps over the int3 in both runs. The error handler mock logs its entry EAX (= its own address in the original).
// 0x005B6D60 (inflate) writes the record table into its destination (this->0x1C = recBlk), so the loop reads what the mock wrote through the pointer the code passed.
// Not driven (limit): the vf12 handle == -1 path (EDI = 0 is dereferenced at [0xC] afterwards: page 0).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZLoadGame_Load.cpp"

namespace {
alignas(16) uint8_t g_zlgStr[0x20];
void logBytes(const void* p, unsigned n) { for (unsigned i = 0; i < n; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]); }
void* __cdecl ZLG_MAlloc(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return lab::retPtr(); }
uint32_t __cdecl ZLG_MFree(uint32_t p) { lab::rec(0x004029D0, nullptr, p); return lab::ret32(); }
uint32_t __cdecl ZLG_MSprintf(char* buf, const char* fmt, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x005A1407, nullptr, fmt, a, b, c);
    memset(buf, static_cast<int>(lab::ret32() & 0xFF), 0x400);
    for (int i = 0; i < 4; ++i) { const uint32_t v = lab::ret32(); memcpy(buf + 4 * i, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall ZLG_M28D0(void* self, void*) { lab::rec(0x005B28D0, nullptr); return lab::ret32(); }
uint32_t __fastcall ZLG_M6D60(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B6D60, nullptr, a, b);
    logBytes(self, 0x15);
    void* const d = reinterpret_cast<void*>(static_cast<uintptr_t>(a));      // inflate into a (= this->0x1C): count + 12-byte records
    lab::put32(d, 0, lab::ret32() % 6);
    for (int i = 1; i < 16; ++i) lab::put32(d, 4 * i, lab::ret32());
    return lab::ret32();
}
void* __fastcall ZLG_Vf48(void* self, void*, void* a) {
    lab::rec(48, self);
    memset(a, static_cast<int>(lab::ret32() & 0xFF), 0x80);
    return g_zlgStr;
}
uint32_t __fastcall ZLG_Vf12(void* self, void*, void* buf, uint32_t a) {
    lab::rec(12, self, a);
    logBytes(buf, 16);
    const uint32_t r = lab::ret32();
    return r == 0xFFFFFFFFu ? 7u : r;
}
uint32_t __fastcall ZLG_Vf23(void* self, void*, void* buf, uint32_t p, uint32_t h, uint32_t a, uint32_t b) {
    lab::rec(23, self, p, h, a, b);
    logBytes(buf, 16);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0xFFFFFFFFu : r;
}
void __cdecl ZLG_ErrRec(uint32_t eaxIn) { lab::rec(0x006A8C88, nullptr, eaxIn); }
__declspec(naked) void ZLG_Err() {      // the error handler: logs its entry EAX (the original's `call eax`)
    __asm {
        push eax
        call ZLG_ErrRec
        add  esp, 4
        ret
    }
}
volatile bool g_zlgVeh = false;
LONG CALLBACK ZLG_IntVeh(EXCEPTION_POINTERS* e) {      // INT3 (handler global = 0): log and resume after the int3 byte, for the original and for ours alike
    if (!g_zlgVeh || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCC00CC00u, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
}

LAB_TEST(0x0042B800, 422, ZLoadGame_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042B800;
    lab::CallMocks cm;
    cm.mock(0x005A1407, (void*)&ZLG_MSprintf);
    cm.mock(0x005B28D0, (void*)&ZLG_M28D0);
    cm.mock(0x004DFA10, (void*)&ZLG_MAlloc);
    cm.mock(0x004029D0, (void*)&ZLG_MFree);
    cm.mock(0x005B6D60, (void*)&ZLG_M6D60);
    cm.sites({0x0042B85F, 0x0042B874, 0x0042B88F, 0x0042B914, 0x0042B91A, 0x0042B92B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recBlk[0x100];
    alignas(16) uint8_t fsblk[0x40];
    alignas(16) uint8_t b1[0x100], b2[0x100], b3[0x100];
    lab::MockVT fsvt;
    fsvt.set(12, (void*)&ZLG_Vf12);
    fsvt.set(23, (void*)&ZLG_Vf23);
    lab::g_retPtrs = {b1, b2, b3};
    lab::SysIf sys;
    sys.vt.set(48, (void*)&ZLG_Vf48);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recBlk, sizeof recBlk);
    sc.add(g_zlgStr, sizeof g_zlgStr);
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    sc.add(b3, sizeof b3);
    sys.declare(sc);
    sc.globalPtr(0x006A8C60, fsblk, sizeof fsblk);
    sc.global(0x006A8C88, 4);
    PVOID veh = AddVectoredExceptionHandler(1, ZLG_IntVeh);
    g_zlgVeh = true;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recBlk, sizeof recBlk);
        lab::fill(c.rng, fsblk, sizeof fsblk);
        lab::fill(c.rng, g_zlgStr, sizeof g_zlgStr);
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b2, sizeof b2);
        lab::fill(c.rng, b3, sizeof b3);
        sys.fill(c.rng);
        lab::putp(fsblk, 0, fsvt.slot);
        lab::putp(self, 0x1C, recBlk);
        lab::put32(recBlk, 0, c.rng.u32() % 6);                 // entry count 0..5 (records of 12 bytes at +4)
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&ZLG_Err)));
        const uint32_t p1 = c.rng.u32(), p2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, p1, p2); }, [&] { return h2::impl::ZLoadGame_Load(self, nullptr, p1, p2); });
    }
    g_zlgVeh = false;
    RemoveVectoredExceptionHandler(veh);
    lab::g_retPtrs.clear();
}
