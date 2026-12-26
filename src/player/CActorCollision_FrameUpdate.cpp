// CActorCollision_FrameUpdate -- 0x0048B380 (1177 bytes) -- actorcollision.cpp: CActorCollision::FrameUpdate() (PS2 twin 00285360, vtable / high match; the PC
// function is reached only through its vtable slot, data xref 0x0064B9B4, no direct caller). Collects the actors that take part in actor-actor collision, sorts
// them by x and runs the pairwise collision check on neighbours closer than 50 units in x, then re-checks the pairs that collided (at most 13 rounds).
// Records (17 bytes each, the array at [this+0x72]): +0 float x, +4 y, +8 z, +0xC the actor (ZGEOM*), +0x10 byte `handled`. Pair list (dwords) at [this+0x76].
//
//   uint32_t __thiscall CActorCollision_FrameUpdate(CActorCollision* this);   // plain RET, no stack argument (thiscall: ESI = ECX)
//   EAX = the pair-list count at the exit (0 when the loop ran out of pairs, the remaining count when it stopped after 13 rounds): `mov eax,[esp+0x14]` / the
//   count kept in EAX at every path to the RET; the PS2 source returns void, PC callers may still read EAX, so it is returned in full.
//
//   list = [[this+0x6E]+0x18];  n = 0;
//   if (list) { list->vf18(&it); ref = list->vf20(&it);                       (vf18 = +0x48, vf20 = +0x50, both pop the one argument)
//     while (it.cur) { geom = GeomRefToPtr 0x00424330(ECX = [g_pSysInterface+0x98], ref);
//       if (geom && geom->vf115(0x2007D0) && !geom->vf265() && !geom->vf182() && ([[geom+8]+0x3C] & 0x1000)) {    (AL tested; +0x1CC, +0x424, +0x2D8)
//         rec = [this+0x72] + 17 * n++;  rec = {0, 0, 0, geom, 0};  geom->vf33(&frame_buf, rec); }               (+0x84)
//       ref = list->vf20(&it); } }
//   qsort 0x005A23B4([this+0x72], n, 17, cmp 0x0048B350);
//   for i < n with !rec[i].handled: lim = rec[i].x + 50.0f;  for j > i (skipping handled): if (!(rec[j].x <= lim or unordered)) break;
//        if (CheckAndHandleCollision 0x0048B820(this, &rec[i], &rec[j])) { pairs[pc++] = i; pairs[pc++] = j; break; }
//   rounds: while (pc && round++ <= 12) { b = pairs[--pc];  ref = rec[b].x;
//        bubble rec[b] up past the unhandled records with x < ref (or unordered), then down past those with x > ref (or unordered);  rec[b].handled = 0;
//        look for a collision partner upwards (x < ref + 50 or unordered) then downwards (x > ref - 50 or unordered): the first one found is pushed as a pair (b, k). }
//
// x87: every float compare (`fld ; fcomp ; fnstsw ax ; test ah,0x41|0x01 ; jz|jnp`), the `x + 50.0f` / `x - 50.0f` limits (fld / fadd|fsub [0x0063FC90] / fstp)
// and the float copy `fld ; fstp` of rec[b].x run the original's instructions in the naked helpers below (a quiet / signalling NaN and the precision control behave
// as in the original); the branch on the status word is C++ on the AH bits the original tests (`test ah,0x41 ; jnp` = exactly one of C0 / C3 set: less or equal).
// Callees: list slot 20's result reaches the GeomRefToPtr argument, so it is called through a naked thunk that enters it with the original's EAX (= &it) and EDX
// (= the vtable) (callee-EAX rule); GeomRefToPtr 0x00424330 (thiscall, `mov ecx,[ecx+4] ; jmp 0x00428470`, which ends `ret 4` on both paths and writes EAX
// first); CheckAndHandleCollision 0x0048B820 (thiscall RET 8, AL tested; on success it sets both records' +0x10 to 1); qsort (cdecl, the caller pops 16).
// Pop counts of the virtual calls, from the original's frame (rule (az)): list vf18 / vf20 pop 1: after each call `lea eax,[esp+0x30]` / `cmp [esp+0x30],edi`
// address the same slot as the pushed pointer, and the loop's `mov ecx,[esp+0x30]` (0x0048B459) and `mov ecx,[esp+0x20]` (0x0048B41A) address the frame slots
// set before the loop on every path; geom vf115 pops 1, vf265 and vf182 pop 0, vf33 pops 2: each of them can be the last call before 0x0048B449, which reads
// [esp+0x30] at the prologue's offset (the loop runs again from there with [esp+0x20] / [esp+0x30] unchanged).
// Frame: the original's 0x6C-byte frame is mirrored by `fr` (fr[k] = [esp+0x10+k]): &it = fr+0x20 ([esp+0x30], room up to the vf33 buffer), the vf33 buffer
// fr+0x48 ([esp+0x58], 36 bytes up to the end of the frame).
// Alignment filler inside the size (not reproduced by this C++ version): 0x0048B4BB nop (1) + 0x0048B4BC lea esp,[esp] (4), executed; 0x0048B54F nop (1),
// executed from 0x0048B547, skipped from 0x0048B545; 0x0048B58B (1) + 0x0048B58C (4), executed; 0x0048B64B (1) + 0x0048B64C (4), executed; 0x0048B78D
// lea ecx,[ecx] (3), executed.
// Verified in the function lab (tests/lab/CActorCollision_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// list->vf20(&it) (+0x50) entered with EAX = &it and EDX = the vtable, like the original (0x0048B3AF / 0x0048B451); returns the callee's EAX.
__declspec(naked) uint32_t __fastcall CActorCollision_FrameUpdate_Next(void* /*list*/, void* /*it*/) {
    __asm {
        mov  eax, edx
        push eax
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 0x50]
        ret
    }
}
// *dst = *src + 50.0f   (fld [src] ; fadd [0x0063FC90] ; fstp [dst])
__declspec(naked) void __fastcall CActorCollision_FrameUpdate_Add50(const void* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fadd dword ptr ds:[0x0063FC90]
        fstp dword ptr [edx]
        ret
    }
}
// *dst = *src - 50.0f   (fld [src] ; fsub [0x0063FC90] ; fstp [dst])
__declspec(naked) void __fastcall CActorCollision_FrameUpdate_Sub50(const void* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fsub dword ptr ds:[0x0063FC90]
        fstp dword ptr [edx]
        ret
    }
}
// *dst = *src through the FPU (fld [src] ; fstp [dst]: a signalling NaN is quieted like in the original)
__declspec(naked) void __fastcall CActorCollision_FrameUpdate_CopyF(const void* /*src*/, void* /*dst*/) {
    __asm {
        fld  dword ptr [ecx]
        fstp dword ptr [edx]
        ret
    }
}
// fld [a] ; fcomp [b] ; fnstsw ax: returns the x87 status word in AX (bits 16..31 undefined; callers test AH only)
__declspec(naked) uint32_t __fastcall CActorCollision_FrameUpdate_Cmp(const void* /*a*/, const void* /*b*/) {
    __asm {
        fld   dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        ret
    }
}

inline uint8_t* CActorCollision_FrameUpdate_Rec(void* self, int idx) {
    return static_cast<uint8_t*>(h2::rdp(self, 0x72)) + idx * 17;
}

// swap the 17-byte record at rc with the one at [this+0x72]+bo, in the original's access order (0x0048B5B2..0x0048B61B / 0x0048B668..0x0048B6C9)
void CActorCollision_FrameUpdate_Swap(void* self, uint8_t* rc, int bo) {
    const uint32_t t0 = h2::rd<uint32_t>(rc, 0x0);
    const uint32_t t1 = h2::rd<uint32_t>(rc, 0x4);
    const uint32_t t2 = h2::rd<uint32_t>(rc, 0x8);
    const uint32_t t3 = h2::rd<uint32_t>(rc, 0xC);
    const uint8_t t4 = h2::rd<uint8_t>(rc, 0x10);
    uint8_t* s = static_cast<uint8_t*>(h2::rdp(self, 0x72)) + bo;
    h2::wr<uint32_t>(rc, 0x0, h2::rd<uint32_t>(s, 0x0));
    h2::wr<uint32_t>(rc, 0x4, h2::rd<uint32_t>(s, 0x4));
    h2::wr<uint32_t>(rc, 0x8, h2::rd<uint32_t>(s, 0x8));
    h2::wr<uint32_t>(rc, 0xC, h2::rd<uint32_t>(s, 0xC));
    h2::wr<uint8_t>(rc, 0x10, h2::rd<uint8_t>(s, 0x10));
    uint8_t* d = static_cast<uint8_t*>(h2::rdp(self, 0x72)) + bo;
    h2::wr<uint32_t>(d, 0x0, t0);
    h2::wr<uint32_t>(d, 0x4, t1);
    h2::wr<uint32_t>(d, 0x8, t2);
    h2::wr<uint32_t>(d, 0xC, t3);
    h2::wr<uint8_t>(d, 0x10, t4);
}

inline uint32_t CActorCollision_FrameUpdate_Check(void* self, const void* a, const void* b) {
    return h2::callThis<uint32_t>(0x0048B820, self, a, b) & 0xFFu;      // CheckAndHandleCollision, AL tested
}
inline void CActorCollision_FrameUpdate_Pair(void* self, int pc, int a, int b) {
    h2::wr<int32_t>(h2::rdp(self, 0x76), pc * 4, a);
    h2::wr<int32_t>(h2::rdp(self, 0x76), (pc + 1) * 4, b);
}
} // namespace

uint32_t __fastcall CActorCollision_FrameUpdate(void* self, void* /*edx*/) {
    uint8_t fr[0x6C];                       // the original's frame: fr[k] = [esp+0x10+k]
    void* it = fr + 0x20;                   // [esp+0x30]
    void* buf = fr + 0x48;                  // [esp+0x58], 36 bytes

    // ---- collect (0x0048B388..0x0048B465)
    int n = 0;
    void* list = h2::rdp(h2::rdp(self, 0x6E), 0x18);
    if (list) {
        h2::vcall<uint32_t>(list, 18, it);
        uint32_t ref = CActorCollision_FrameUpdate_Next(h2::rdp(h2::rdp(self, 0x6E), 0x18), it);
        if (h2::rd<uint32_t>(it, 0) != 0) {
            int off = 0;
            do {
                void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
                void* geom = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, eng, ref)));
                if (geom && (h2::vcall<uint32_t>(geom, 115, 0x002007D0u) & 0xFFu) && !(h2::vcall<uint32_t>(geom, 265) & 0xFFu) &&
                    !(h2::vcall<uint32_t>(geom, 182) & 0xFFu) && (h2::rd<uint32_t>(h2::rdp(geom, 8), 0x3C) & 0x1000u)) {
                    uint8_t* rec = static_cast<uint8_t*>(h2::rdp(self, 0x72)) + off;
                    off += 17;
                    h2::wr<uint32_t>(rec, 0x0, 0);
                    h2::wr<uint32_t>(rec, 0x4, 0);
                    h2::wr<uint32_t>(rec, 0x8, 0);
                    h2::wr<uint32_t>(rec, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(geom)));
                    h2::wr<uint8_t>(rec, 0x10, 0);
                    ++n;
                    h2::vcall<uint32_t>(geom, 33, buf, rec);
                }
                ref = CActorCollision_FrameUpdate_Next(h2::rdp(h2::rdp(self, 0x6E), 0x18), it);
            } while (h2::rd<uint32_t>(it, 0) != 0);
        }
    }
    h2::callCdecl<uint32_t>(0x005A23B4, h2::rd<uint32_t>(self, 0x72), static_cast<uint32_t>(n), 0x11u, 0x0048B350u);   // qsort

    // ---- first pass: neighbours within 50 in x (0x0048B47A..0x0048B537)
    int pc = 0;
    for (int i = 0; i < n; ++i) {
        uint8_t* ri = CActorCollision_FrameUpdate_Rec(self, i);
        if (h2::rd<uint8_t>(ri, 0x10) != 0) continue;
        float lim;
        CActorCollision_FrameUpdate_Add50(ri, &lim);
        for (int j = i + 1; j < n; ++j) {
            uint8_t* rj = CActorCollision_FrameUpdate_Rec(self, j);
            if (h2::rd<uint8_t>(rj, 0x10) != 0) continue;
            if (((CActorCollision_FrameUpdate_Cmp(rj, &lim) >> 8) & 0x41u) == 0) break;          // rj.x > lim
            if (CActorCollision_FrameUpdate_Check(self, ri, rj)) {
                CActorCollision_FrameUpdate_Pair(self, pc, i, j);
                pc += 2;
                break;
            }
        }
    }

    // ---- rounds over the pairs that collided (0x0048B53B..0x0048B80B)
    int round = 0;
    while (pc != 0) {
        if (round++ > 12) break;
        int b = h2::rd<int32_t>(h2::rdp(self, 0x76), (pc - 1) * 4);
        --pc;
        int bo = b * 17;
        float ref;
        CActorCollision_FrameUpdate_CopyF(static_cast<uint8_t*>(h2::rdp(self, 0x72)) + bo, &ref);

        for (int e = b + 1; e < n; ++e) {                                   // bubble up
            uint8_t* rc = CActorCollision_FrameUpdate_Rec(self, e);
            if (h2::rd<uint8_t>(rc, 0x10) != 0) continue;
            if (((CActorCollision_FrameUpdate_Cmp(rc, &ref) >> 8) & 0x01u) == 0) break;          // rc.x >= ref
            CActorCollision_FrameUpdate_Swap(self, rc, bo);
            b = e;
            bo = e * 17;
        }
        for (int d = b - 1; d >= 0; --d) {                                  // bubble down
            uint8_t* rc = CActorCollision_FrameUpdate_Rec(self, d);
            if (h2::rd<uint8_t>(rc, 0x10) != 0) continue;
            const uint32_t f = (CActorCollision_FrameUpdate_Cmp(rc, &ref) >> 8) & 0x41u;
            if (f == 0x01u || f == 0x40u) break;                            // rc.x <= ref (`jnp`)
            CActorCollision_FrameUpdate_Swap(self, rc, bo);
            b = d;
            bo = d * 17;
        }

        float lim;
        CActorCollision_FrameUpdate_Add50(&ref, &lim);
        uint8_t* base = static_cast<uint8_t*>(h2::rdp(self, 0x72));
        h2::wr<uint8_t>(base, bo + 0x10, 0);
        bool found = false;
        for (int e = b + 1; e < n; ++e) {                                   // partner above
            uint8_t* b72 = static_cast<uint8_t*>(h2::rdp(self, 0x72));
            uint8_t* rb = b72 + bo;
            uint8_t* rc = b72 + e * 17;
            if (h2::rd<uint8_t>(rc, 0x10) != 0) continue;
            if (((CActorCollision_FrameUpdate_Cmp(rc, &lim) >> 8) & 0x01u) == 0) break;          // rc.x >= ref + 50
            if (CActorCollision_FrameUpdate_Check(self, rb, rc)) {
                CActorCollision_FrameUpdate_Pair(self, pc, b, e);
                pc += 2;
                found = true;
                break;
            }
        }
        if (found) continue;

        CActorCollision_FrameUpdate_Sub50(&ref, &lim);
        for (int d = b - 1; d >= 0; --d) {                                  // partner below
            uint8_t* b72 = static_cast<uint8_t*>(h2::rdp(self, 0x72));
            uint8_t* rc = b72 + d * 17;
            uint8_t* rb = b72 + bo;
            if (h2::rd<uint8_t>(rc, 0x10) != 0) continue;
            const uint32_t f = (CActorCollision_FrameUpdate_Cmp(rc, &lim) >> 8) & 0x41u;
            if (f == 0x01u || f == 0x40u) break;                            // rc.x <= ref - 50 (`jnp`)
            if (CActorCollision_FrameUpdate_Check(self, rb, rc)) {
                CActorCollision_FrameUpdate_Pair(self, pc, b, d);
                pc += 2;
                break;
            }
        }
    }
    return static_cast<uint32_t>(pc);
}

} // namespace h2::impl
