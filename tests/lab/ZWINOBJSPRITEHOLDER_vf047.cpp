// Differential test: ZWINOBJSPRITEHOLDER_vf047 (0x005AF460) against the original code (unlink the iterator's node from the holder's doubly linked list, advance the iterator).
//  * the iterator a1 = { node*, int dir }. The node lives in a 0x100-byte arena at +0x80; its prev/next fields are 0 or pointers into the arena (node itself, node-4, node+4 included);
//    dir covers 0, +-1, INT_MIN, INT_MAX and random (the compare is SIGNED). The iterator struct is a separate block or ALIASES the node (a1 = node, node-4, node+4: the original writes
//    a1->node = [node] / [node+4] and then re-reads the node's fields);
//  * this->0x24 is 0 about half of the time (lazy creation of the pool object: allocator slot 1 (RET 4) through the global 0x006A8C58, which is declared as a pointer fixture and is
//    null a third of the time -> the CRT malloc 0x005A0D7B, __cdecl, site 0x005AF4A1) and an existing mock pool object otherwise. The pool object's real vtable 0x0063B530 slot 1
//    (0x0063B534 in the image) is PATCHED to the slot-1 mock for the duration of the test. The mock logs ECX and the node and half of the time rewrites the node's fields;
//  * NOT COMPARABLE (page 0 cannot be mapped): (a) a null iterator node: after the diagnostic call (a __cdecl call of slot 9 of the object at the global 0x006A8C5C, ECX = its vtable,
//    EAX = the object, first stack argument = the object, second = 0x006997A4) the original dereferences 0; (b) a failed allocation (allocator or malloc returning 0): the original
//    stores 0 in this->0x24 and dereferences null. A vectored handler resumes the ORIGINAL there (EDX := a mock vtable / ESI := a dummy node); the reimplementation is run under SEH
//    and must crash, and its call log must be a PREFIX of the original's (so the diagnostic call / the allocation call are compared, the continuation is not).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf047.cpp"

namespace {
uint8_t* g_arena = nullptr;
uint8_t* g_newObj = nullptr;
void* g_nullVt = nullptr;
bool g_allocFail = false;
bool g_vehArm = false;
bool g_special = false;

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
    if (cx->Eip == 0x005AF4D8 && cx->Ecx == 0) {    // mov edx,[ecx] with the failed allocation's null
        cx->Edx = (DWORD)(uintptr_t)g_nullVt;
        cx->Eip += 2;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (cx->Esi == 0 && cx->Eip >= 0x005AF460 && cx->Eip < 0x005AF52A) {   // the null iterator node: give the original a dummy node and retry the instruction
        cx->Esi = (DWORD)(uintptr_t)g_arena + 0x20;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
uint32_t __cdecl HList(void* ecxv, uint32_t node) {
    lab::rec(0xB1u, ecxv, node);
    const uint32_t r = lab::ret32();
    if (node != 0 && !g_special && (r & 1)) lab::put32((void*)(uintptr_t)node, 0, pickPtr(lab::ret32()));
    if (node != 0 && !g_special && (r & 2)) lab::put32((void*)(uintptr_t)node, 4, pickPtr(lab::ret32()));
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
uint32_t __cdecl HDbg(void* ecxv, uint32_t eaxIn, uint32_t obj, uint32_t str) {
    lab::rec(0xD9u, ecxv, obj, str, eaxIn);
    return lab::ret32();
}
__declspec(naked) void MDbg() {             // slot 9 of the diagnostic object: __cdecl (object, string), ECX = vtable, EAX = object
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HDbg
        add  esp, 16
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
int RunGuarded(void* self, void* a1) {          // the reimplementation under SEH: a null dereference (page 0) ends it
    __try {
        h2::impl::ZWINOBJSPRITEHOLDER_vf047(self, nullptr, a1);
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 1;
    }
}
} // namespace

LAB_TEST(0x005AF460, 202, ZWINOBJSPRITEHOLDER_vf047) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AF460;
    void* const veh = AddVectoredExceptionHandler(1, Veh);
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&MMalloc);
    cm.sites({0x005AF4A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    RdataPatch patchSlot1(0x0063B534, (void*)&MList);                 // slot 1 of the pool object's real vtable 0x0063B530
    lab::MockVT vtA, vtB, avt, nullVt, dvt;
    vtA.set(1, (void*)&MList);
    vtB.set(1, (void*)&MList);
    avt.set(1, (void*)&MAlloc);
    nullVt.set(1, (void*)&MList);
    dvt.set(9, (void*)&MDbg);
    g_nullVt = nullVt.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t listA[0x40];
    alignas(16) uint8_t listB[0x40];
    alignas(16) uint8_t newObj[0x40];
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t alloc[0x40];
    alignas(16) uint8_t dbg[0x40];
    alignas(16) uint8_t sblk[0x10];
    g_arena = arena;
    g_newObj = newObj;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(listA, sizeof listA);
    sc.add(listB, sizeof listB);
    sc.add(newObj, sizeof newObj);
    sc.add(arena, sizeof arena);
    sc.add(alloc, sizeof alloc);
    sc.add(dbg, sizeof dbg);
    sc.add(sblk, sizeof sblk);
    sc.globalPtr(0x006A8C58, alloc, 0);
    sc.globalPtr(0x006A8C5C, dbg, 0);
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, listA, sizeof listA);
        lab::fill(c.rng, listB, sizeof listB);
        lab::fill(c.rng, newObj, sizeof newObj);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, dbg, sizeof dbg);
        lab::fill(c.rng, sblk, sizeof sblk);
        lab::putp(listA, 0, vtA.slot);
        lab::putp(listB, 0, vtB.slot);
        lab::putp(alloc, 0, avt.slot);
        lab::putp(dbg, 0, dvt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : alloc, 0);
        const uint32_t kind = c.rng.below(24);
        const bool nullNode = (kind == 0);                            // a null iterator node: original only
        const bool failAlloc = (kind == 1);                           // a failed allocation: original only
        lab::put32(self, 0x24, (failAlloc || (kind & 2) == 0) ? 0u : (uint32_t)(uintptr_t)((kind & 4) ? listA : listB));
        const uint32_t node = (uint32_t)(uintptr_t)arena + 0x80;
        lab::put32(arena, 0x80, pickPtr(c.rng.u32()));
        lab::put32(arena, 0x84, pickPtr(c.rng.u32()));
        lab::put32(arena, 0x20, pickPtr(c.rng.u32()));                // the dummy node used by the VEH for a null iterator node
        lab::put32(arena, 0x24, pickPtr(c.rng.u32()));
        const uint32_t alias = nullNode ? 0 : c.rng.below(8);
        g_special = (alias == 0 && c.rng.below(12) == 0 && !nullNode);
        if (g_special) {                                              // prev = node + 1..3: the store [prev+4] = [node+4] overlaps [node+4] itself and turns the garbage next
            lab::put32(arena, 0x80, node + 1u + c.rng.below(3));      // pointer 0xXX000000 into 0 (-> the else path): the original RE-READS [node+4] after that store
            lab::put32(arena, 0x84, (c.rng.u32() | 1u) << 24);
        }
        void* a1 = sblk;
        static const int32_t dirs[] = {0, 1, -1, INT32_MIN, INT32_MAX, 5, -7};
        const uint32_t dirv = (c.rng.below(3) == 0) ? c.rng.u32() : (uint32_t)dirs[c.rng.below(7)];
        if (alias == 1) {                                             // iterator == node: S[0] = [node] = node (prev = itself), S[4] = [node+4] = next/dir
            a1 = arena + 0x80;
            lab::put32(arena, 0x80, node);
            lab::put32(arena, 0x84, c.rng.below(2) ? 0u : pickPtr(c.rng.u32() | 6u));
        } else if (alias == 2) {                                      // iterator = node - 4: S[0] = [node-4] = node, S[4] = [node] (prev)
            a1 = arena + 0x7C;
            lab::put32(arena, 0x7C, node);
        } else if (alias == 3) {                                      // iterator = node + 4: S[0] = [node+4] = node (next = itself), S[4] = [node+8]
            a1 = arena + 0x84;
            lab::put32(arena, 0x84, node);
            lab::put32(arena, 0x88, dirv);
        } else {
            lab::put32(sblk, 0, nullNode ? 0u : node);
            lab::put32(sblk, 4, dirv);
        }
        g_allocFail = failAlloc;
        if (nullNode || failAlloc) {
            const uint32_t seed = c.rng.u32();
            sc.save();
            lab::g_env.reset(seed);
            g_vehArm = true;
            lab::Orig(c, [&] { return original(self, a1); });
            g_vehArm = false;
            const std::vector<uint32_t> logO = lab::g_env.log;
            sc.restore();
            lab::g_env.reset(seed);
            const int crashed = RunGuarded(self, a1);
            const std::vector<uint32_t> logM = lab::g_env.log;
            sc.restore();
            g_allocFail = false;
            c.eq32((uint32_t)crashed, 1u, "reimplementation crashes like the original (null dereference)");
            c.eq32(logM.size() <= logO.size() ? 1u : 0u, 1u, "reimplementation log is a prefix");
            bool same = true;
            for (size_t k = 0; k < logM.size() && k < logO.size(); ++k) same = same && (logM[k] == logO[k]);
            c.eq32(same ? 1u : 0u, 1u, "log prefix equals the original's");
            continue;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf047(self, nullptr, a1); });
    }
    g_allocFail = false;
    RemoveVectoredExceptionHandler(veh);
}
