// Differential test: ZBoneModifyBase_GetAttachedBaseGeomBoneId (0x006144F0), __thiscall, one stack argument (RET 4). Global fixture g_pSysInterface (sysif.h; the original reaches it through the
// .rdata cell 0x006643D8). The function pointer in the .rdata dword 0x00664418 (real target 0x00424300, thiscall RET 4) is patched with a __fastcall logging mock returning a scripted key (g_key),
// restored afterwards. The record table at this+0x61 (stride 0x38) gets a matching key in one of the records in most cases; the count [this+0x221] is 0..5.
//   LIMIT: the real 0x00424300 never runs (mocked: ECX = [sys+0x98] and the argument are logged).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBoneModifyBase_GetAttachedBaseGeomBoneId.cpp"

namespace {
uint32_t g_key = 0;
uint32_t __fastcall MKey(void* ecxv, void*, uint32_t a) { lab::rec(0x00664418u, ecxv, a); return g_key; }
struct DwordPatch {
    uintptr_t slot; uint32_t old;
    DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~DwordPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x006144F0, 79, ZBoneModifyBase_GetAttachedBaseGeomBoneId) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x006144F0;
    DwordPatch p0(0x00664418, (void*)&MKey);
    lab::SysIf sys;
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t n = c.rng.below(6);
        lab::put32(self, 0x221, n);
        g_key = c.rng.u32();
        if (n && c.rng.below(4) != 0) lab::put32(self, 0x61 + 0x38 * c.rng.below(n), g_key);
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id); }, [&] { return h2::impl::ZBoneModifyBase_GetAttachedBaseGeomBoneId(self, nullptr, id); });
    }
}
