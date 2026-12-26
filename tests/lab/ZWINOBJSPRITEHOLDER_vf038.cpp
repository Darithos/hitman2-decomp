// Differential test: ZWINOBJSPRITEHOLDER_vf038 (0x005AF3B0) against the original code (unlink a node from the holder's doubly linked list after handing it to a lazily created pool object).
//  * the node lives in a 0x100-byte arena at +0x80, a1 = node + 8 - this->0x18 * 4 (the count is random, so the 32-bit arithmetic wraps); the node's prev/next fields are 0 or pointers
//    into the arena that include the node itself, node-4 and node+4 (aliasing: the original re-reads [node+4] after storing to [prev+4]);
//  * this->0x24 is 0 half of the time (lazy creation of the 0x1C-byte pool object) and an existing mock pool object (slot 1 mocked, RET 4) otherwise;
//  * allocation: the allocator-pointer global 0x006A8C58 (reached through the .rdata constant 0x006643CC) is declared as a pointer fixture and is null a third of the time (the CRT
//    malloc 0x005A0D7B, __cdecl, site 0x005AF3DE, mocked). The allocator's slot 1 (RET 4) and the malloc mock return the test's pool block (the real pool object's vtable 0x0063B530 is
//    written into it, and its slot 1 at 0x0063B534 in the real image is PATCHED to the same slot-1 mock for the duration of the test, so the call lands in the mock, not in game code);
//  * the slot-1 mock of the pool object logs ECX and the node argument and half of the time rewrites the node's prev/next fields (the original reads them AFTER the call);
//  * FAILED ALLOCATION (allocator or malloc returning 0): the original stores 0 and dereferences null (it crashes in the real game, and page 0 cannot be mapped here). A vectored
//    handler resumes the ORIGINAL there (EDX := a mock vtable, EIP += 2): these iterations run the original only (for instruction coverage), nothing is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf038.cpp"

namespace {
uint8_t* g_arena = nullptr;
uint8_t* g_newObj = nullptr;
void* g_nullVt = nullptr;
bool g_allocFail = false;
bool g_vehArm = false;
bool g_special = false;                              // the unaligned-prev case: the slot-1 mock must leave the node alone

uint32_t pickPtr(uint32_t x) {                      // 0 or a pointer into the arena (never beyond arena+0xF8)
    const uint32_t node = (uint32_t)(uintptr_t)g_arena + 0x80;
    switch (x % 10) {
        case 0: case 1: return 0;
        case 2: return node;
        case 3: return node - 4;
        case 4: return node + 4;
        case 5: return node + 8;
        default: return (uint32_t)(uintptr_t)g_arena + 4u * (1u + ((x >> 4) % 0x3Cu));
    }
}
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {
    if (!g_vehArm || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == 0x005AF415 && cx->Ecx == 0) {    // mov edx,[ecx] with the failed allocation's null
        cx->Edx = (DWORD)(uintptr_t)g_nullVt;
        cx->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
uint32_t __cdecl HList(void* ecxv, uint32_t node) {
    lab::rec(0xB1u, ecxv, node);
    const uint32_t r = lab::ret32();
    if (!g_special && (r & 1)) lab::put32((void*)(uintptr_t)node, 0, pickPtr(lab::ret32()));
    if (!g_special && (r & 2)) lab::put32((void*)(uintptr_t)node, 4, pickPtr(lab::ret32()));
    return lab::ret32();
}
__declspec(naked) void MList() {            // __thiscall, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        call HList
        add  esp, 8
        ret  4
    }
}
uint32_t __cdecl HAlloc(void* ecxv, uint32_t n) {
    lab::rec(0xA1u, ecxv, n);
    return g_allocFail ? 0u : (uint32_t)(uintptr_t)g_newObj;
}
__declspec(naked) void MAlloc() {           // allocator slot 1: __thiscall, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        call HAlloc
        add  esp, 8
        ret  4
    }
}
uint32_t __cdecl HMalloc(uint32_t n) {
    lab::rec(0x005A0D7B, nullptr, n);
    return g_allocFail ? 0u : (uint32_t)(uintptr_t)g_newObj;
}
__declspec(naked) void MMalloc() {          // __cdecl, one stack argument
    __asm {
        push dword ptr [esp + 4]
        call HMalloc
        add  esp, 4
        ret
    }
}
struct RdataPatch {                         // temporarily overwrite a dword of the (read-only) image
    uint32_t* p;
    uint32_t old;
    RdataPatch(uint32_t addr, void* fn) : p((uint32_t*)(uintptr_t)addr), old(*p) {
        DWORD o;
        VirtualProtect(p, 4, PAGE_READWRITE, &o);
        *p = (uint32_t)(uintptr_t)fn;
        VirtualProtect(p, 4, o, &o);
    }
    ~RdataPatch() {
        DWORD o;
        VirtualProtect(p, 4, PAGE_READWRITE, &o);
        *p = old;
        VirtualProtect(p, 4, o, &o);
    }
};
} // namespace

LAB_TEST(0x005AF3B0, 165, ZWINOBJSPRITEHOLDER_vf038) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005AF3B0;
    void* const veh = AddVectoredExceptionHandler(1, Veh);
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005AF3DE});
    if (!cm.ok()) c.fail("call mock setup failed");
    RdataPatch patchSlot1(0x0063B534, (void*)&MList);                 // slot 1 of the pool object's real vtable 0x0063B530
    lab::MockVT vtA, vtB, avt, nullVt;
    vtA.set(1, (void*)&MList);
    vtB.set(1, (void*)&MList);
    avt.set(1, (void*)&MAlloc);
    nullVt.set(1, (void*)&MList);
    g_nullVt = nullVt.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    alignas(16) uint8_t newObj[0x40];
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t alloc[0x40];
    g_arena = arena;
    g_newObj = newObj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(newObj, sizeof newObj);
    sc.add(arena, sizeof arena);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C58, alloc, 0);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, newObj, sizeof newObj);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(listA, 0, vtA.slot);
        lab::putp(listB, 0, vtB.slot);
        lab::putp(alloc, 0, avt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        const uint32_t cnt = c.rng.below(3) == 0 ? c.rng.below(16) : c.rng.u32();
        lab::put32(self, 0x18, cnt);
        const uint32_t k = c.rng.below(20);
        const bool crash = (k == 0);                                  // failed allocation: original only
        lab::put32(self, 0x24, (crash || (k & 1)) ? 0u : (uint32_t)(uintptr_t)((k & 2) ? listA : listB));
        const uint32_t node = (uint32_t)(uintptr_t)arena + 0x80;
        lab::put32(arena, 0x80, pickPtr(c.rng.u32()));
        lab::put32(arena, 0x84, pickPtr(c.rng.u32()));
        g_special = (c.rng.below(12) == 0);
        if (g_special) {                                              // prev = node + 1..3: the store [prev+4] = [node+4] overlaps [node+4] itself and turns the garbage next
            lab::put32(arena, 0x80, node + 1u + c.rng.below(3));      // pointer 0xXX000000 into 0 (-> the else path): the original RE-READS [node+4] after that store
            lab::put32(arena, 0x84, (c.rng.u32() | 1u) << 24);
        }
        const uint32_t a1 = node + 8u - cnt * 4u;
        g_allocFail = crash;
        if (crash) {
            sc.save();
            lab::g_env.reset(c.rng.u32());
            g_vehArm = true;
            lab::Orig(c, [&] { return original(self, a1); });
            g_vehArm = false;
            sc.restore();
            g_allocFail = false;
            continue;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf038(self, nullptr, a1); });
    }
    g_allocFail = false;
    RemoveVectoredExceptionHandler(veh);
}
