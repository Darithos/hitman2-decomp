// Differential test: CActorCollision_FrameUpdate (0x0048B380, 1177 bytes, CActorCollision::FrameUpdate()): __thiscall, no stack argument, plain RET; EAX (the
// pair count) compared in full.
// Objects: this (0x80 bytes: +0x6E -> holder, +0x72 -> 256-byte record array, +0x76 -> 48-dword pair list), holder (+0x18 -> the actor list, or null), the
// list (vtable slots 18 / 20), five geoms (vtable slots 115 / 265 / 182 / 33, +8 -> a flag block whose +0x3C carries bit 0x1000 or not), g_pSysInterface
// (sysif.h; [blk+0x98] = the engine object handed to GeomRefToPtr as ECX). Every block is compared after the run.
// Mocks (no raw stack address is logged: the frames differ):
//   list vf18 (1 arg, &it): logs this, remembers &it, writes 0x28 random bytes there (the room up to the vf33 buffer);
//   list vf20 (1 arg, &it): NAKED pass-through: logs this, whether the pointer is the remembered &it and whether its entry EAX equals &it (the original enters
//     it with EAX = &it); writes it.cur (non-zero for the first kp_lim calls of a run, then 0: ends the collect loop, rule (z)); returns its entry EAX or a
//     random ref;
//   GeomRefToPtr 0x00424330 (thiscall RET 4): logs ECX and the ref (as the marker 0xEEEE0001 when it is the &it pointer), returns one of the geoms or 0;
//   geom vf115 (1 arg) / vf265 / vf182 (0 args): AL scripted under random bits 8..31; geom vf33 (2 args: buf, rec): logs this, rec and buf - &it (0x28 in the
//     original's frame), writes 36 random bytes to buf and 3 scripted floats (x mostly in [0, 150], sometimes equal to the previous x, +-0, NaN, inf) to rec;
//   qsort 0x005A23B4 (cdecl, 4 args): logs them, swaps the first and last record on scripted calls;
//   CheckAndHandleCollision 0x0048B820 (thiscall RET 8): logs this and both record pointers; succeeds with a per-case probability, and on success sets both
//     records' +0x10 to 1 and sometimes rewrites their x (as the real one does).
// Run at FNLAB_PC 24 / 53 / 64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/CActorCollision_FrameUpdate.cpp"

namespace {
void* kp_it = nullptr;
uint32_t kp_cnt = 0, kp_lim = 0, kp_succ = 0, kp_lastX = 0;
uint8_t* kp_geoms[5] = {};

void kp_reset() { kp_it = nullptr; kp_cnt = 0; kp_lastX = 0; }

uint32_t kp_x() {
    static const uint32_t k[] = {0x00000000u, 0x80000000u, 0x7FC00000u, 0x7F800000u, 0xFF800000u, 0x42480000u, 0x7FA00001u, 0x42C80000u};
    const uint32_t r = lab::ret32();
    uint32_t u;
    if ((r & 7) == 0) u = kp_lastX;
    else if ((r & 31) == 1) u = k[(r >> 5) % 8];
    else { const float f = lab::g_env.ret.f(0.0f, 150.0f); memcpy(&u, &f, 4); }
    kp_lastX = u;
    return u;
}

uint32_t __fastcall kp_First(void* self, void*, uint8_t* it) {           // list->vf18(&it)
    lab::rec(0x18018, self);
    kp_it = it;
    for (int i = 0; i < 0x28; i += 4) lab::put32(it, i, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl kp_NextH(void* self, uint8_t* it, uint32_t entryEax) {
    lab::rec(0x18020, self, (uint32_t)(it == kp_it), (uint32_t)(entryEax == (uint32_t)(uintptr_t)it));
    const uint32_t cur = (kp_cnt++ < kp_lim) ? (lab::ret32() | 1u) : 0u;
    lab::put32(it, 0, cur);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? entryEax : lab::ret32();
}
__declspec(naked) void kp_Next() {                                        // list->vf20(&it), RET 4, EAX pass-through
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call kp_NextH
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall kp_GeomRef(void* eng, void*, uint32_t ref) {         // 0x00424330
    lab::rec(0x00424330, eng, ref == (uint32_t)(uintptr_t)kp_it ? 0xEEEE0001u : ref);
    const uint32_t r = lab::ret32();
    return (r % 6) == 5 ? 0u : (uint32_t)(uintptr_t)kp_geoms[r % 6 % 5];
}
uint32_t __fastcall kp_Is(void* self, void*, uint32_t type) {            // geom->vf115(0x2007D0)
    lab::rec(0x18115, self, type);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 7) != 0 ? 1u : 0u);
}
uint32_t __fastcall kp_V265(void* self, void*) {
    lab::rec(0x18265, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 7) == 0 ? 1u : 0u);
}
uint32_t __fastcall kp_V182(void* self, void*) {
    lab::rec(0x18182, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 7) == 0 ? 1u : 0u);
}
uint32_t __fastcall kp_Pos(void* self, void*, uint8_t* buf, uint8_t* rec) {   // geom->vf33(buf, rec)
    lab::rec(0x18033, self, rec, (uint32_t)(buf - (uint8_t*)kp_it));
    for (int i = 0; i < 36; i += 4) lab::put32(buf, i, lab::ret32());
    lab::put32(rec, 0, kp_x());
    lab::put32(rec, 4, lab::ret32());
    lab::put32(rec, 8, lab::ret32());
    return lab::ret32();
}
void __cdecl kp_Qsort(uint8_t* base, uint32_t n, uint32_t w, uint32_t cmp) {   // 0x005A23B4
    lab::rec(0x005A23B4, nullptr, base, n, w, cmp);
    if (n >= 2 && (lab::ret32() & 1)) {
        uint8_t t[17];
        memcpy(t, base, 17);
        memcpy(base, base + (n - 1) * 17, 17);
        memcpy(base + (n - 1) * 17, t, 17);
    }
}
uint32_t __fastcall kp_Check(void* self, void*, uint8_t* a, uint8_t* b) {    // 0x0048B820
    lab::rec(0x0048B820, self, a, b);
    const uint32_t r = lab::ret32();
    const uint32_t ok = (r % 100) < kp_succ ? 1u : 0u;
    if (ok) {
        if (lab::ret32() & 1) { lab::put32(a, 0, kp_x()); lab::put32(b, 0, kp_x()); }
        a[0x10] = 1;
        b[0x10] = 1;
    }
    return (lab::ret32() & 0xFFFFFF00u) | ok;
}
} // namespace

LAB_TEST(0x0048B380, 1177, CActorCollision_FrameUpdate) {
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&kp_GeomRef);
    cm.mock(0x005A23B4, (void*)&kp_Qsort);
    cm.mock(0x0048B820, (void*)&kp_Check);
    cm.sites({0x0048B3D2, 0x0048B475, 0x0048B4E2, 0x0048B740, 0x0048B7B1});
    if (!cm.ok()) { c.fail("call mocks"); return; }

    lab::MockVT vtL, vtG;
    vtL.set(18, (void*)&kp_First);
    vtL.set(20, (void*)&kp_Next);
    vtG.set(115, (void*)&kp_Is);
    vtG.set(265, (void*)&kp_V265);
    vtG.set(182, (void*)&kp_V182);
    vtG.set(33, (void*)&kp_Pos);

    alignas(16) static uint8_t self[0x80], holder[0x20], list[0x10], recs[256], pairs[48 * 4];
    alignas(16) static uint8_t geoms[5][0x20], flags[5][0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(holder, sizeof holder);
    sc.add(list, sizeof list);
    sc.add(recs, sizeof recs);
    sc.add(pairs, sizeof pairs);
    for (int g = 0; g < 5; ++g) { sc.add(geoms[g], sizeof geoms[g]); sc.add(flags[g], sizeof flags[g]); kp_geoms[g] = geoms[g]; }
    sys.declare(sc);

    int limitExits = 0;                     // cases that left through the 13-round limit (EAX = remaining pair count, non-zero)
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, recs, sizeof recs);
        lab::fill(c.rng, pairs, sizeof pairs);
        lab::putp(self, 0x6E, holder);
        lab::putp(self, 0x72, recs);
        lab::putp(self, 0x76, pairs);
        lab::putp(holder, 0x18, (c.rng.u32() % 10) == 0 ? nullptr : list);
        lab::putp(list, 0, vtL.slot);
        for (int g = 0; g < 5; ++g) {
            lab::fill(c.rng, geoms[g], sizeof geoms[g]);
            lab::fill(c.rng, flags[g], sizeof flags[g]);
            lab::putp(geoms[g], 0, vtG.slot);
            lab::putp(geoms[g], 8, flags[g]);
            const uint32_t fl = lab::get32(flags[g], 0x3C);
            lab::put32(flags[g], 0x3C, (c.rng.u32() % 5) == 0 ? (fl & ~0x1000u) : (fl | 0x1000u));
        }
        sys.fill(c.rng);
        kp_lim = c.rng.u32() % 13;
        static const uint32_t succ[] = {10, 40, 70, 95};
        kp_succ = succ[c.rng.u32() % 4];
        lab::Both(c, sc, c.rng.u32(),
                  [&] { kp_reset(); const uint32_t e = ((uint32_t(__thiscall*)(void*))0x0048B380)(self); if (e) ++limitExits; return e; },
                  [&] { kp_reset(); return h2::impl::CActorCollision_FrameUpdate(self, nullptr); });
    }
    if (limitExits == 0) c.fail("the 13-round exit (0x0048B55A) was never driven");
}
