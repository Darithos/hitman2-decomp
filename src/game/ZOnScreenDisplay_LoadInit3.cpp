// ZOnScreenDisplay::LoadInit3() -- 0x00561F20 (1,021 bytes) -- third load stage of the HUD: screen size from the renderer, health-bar window size, compass,
// health, five HUD child geoms looked up by reference + event, the 23 per-element tables (allocated here), and the camera geom.
//
//   uint32_t __thiscall ZOnScreenDisplay_LoadInit3(ZOnScreenDisplay* this);       // plain RET, no stack arguments (ECX = this, read at once); EAX: see below
//
// sys = g_pSysInterface (0x006A8C64, re-read before every use); R = sys->0x170C (the renderer; PS2 twin: ZRender, slots GetSizeX/GetSizeY/GetCamera)
//   [5F9] = (float)R.vf44();   [5FD] = (float)R.vf45();               (FILD / FSTP; R and sys re-read for the second call; [661] is read before the second FSTP)
//   W = [661]; W.vf139(0);                                               (W = the health-bar window, read again before each use)
//   Y = [[659]+8] + 0x40 (read BEFORE the next call);  s = 0x00562860(this) (GetSystem: a pointer, its float +0x94 is the HUD scale)
//   f1 = float(s.94 * 38.0 * 0.25)  (kept on the x87 stack, also stored as a float local L14)
//   [669] = float(((Y.4 + Y.4) - 12.0) * 0.25);  v = {float(f1), [669] (re-read)};  [661].vf142(&v, 0)
//   s = 0x00562860(this); [66D] = float(s.94 * L14 * 0.01)
//   0x005626E0(this) (InitCompass);  0x00563290(this, [671]) (SetHealth)
//   5 x  { r = GeomRefToPtr(sys->0x98, [ref]); if (r) { e = r.vf58(&key); if (e) [ref+4] = e; } }    refs 61D/625/62D/685/6C5, keys 0x68F904 / 0x691774 x2 / 0x693650 / 0x6917BC
//   0x005C2BE0(this+0x5D1) (mreset);  [5F5] = 10.0f
//   for i = 0..22: n = 0
//       i <= 21: n = 15; s = 0x00562860(this); [121+4i] = __ftol(s.94 * (int)[121+4i])            (FLD / FIMUL / call __ftol)
//       i == 22: n = 1;  a = __ftol((int)[179] * 0.25); b = (int)[1D5] loaded; [179] = a; [1D5] = __ftol(b * 0.5)
//       E = this + 0x2C*i;  p = new(8) (0x004DFA10, cdecl); [E+1D9] = p; q = new(n*40); [[E+1D9]+4] = q; [[E+1D9]] = 0; [E+1ED] = 0
//       for k < n (record o = 0x28*k), every base pointer re-read from memory as in the original:
//           i == 22: T = [[5A1]+4]: T.o = 0, T.o+4 = 0, T.o+8 = 0 (one read), then +C = 0.25f, +10 = 0.5f, +14 = 0, +18 = 0.5f, +24 = -1 (a read for each)
//           i <= 21: T = [[E+1D9]+4]: the same with +C = 0, +10 = 1.0f, +14 = 0, +18 = 1.0f, +24 = -1
//       [E+1DD] = n
//   byte [601] = 1;  c = R.vf33(0) (GetCamera(0));  res = GeomRefToPtr(sys->0x98 (sys re-read), c);  [5CD] = res;  return res
//
// EAX AT THE RET: the result of the last GeomRefToPtr (0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`; 0x00428470 returns 0 or [x+0x54], RET 4: all of EAX on both paths).
// Callees (RET n read in their asm): 0x00562860 GetSystem (RET, no stack args; ECX ignored but set to this as in the original; EAX = GeomRefToPtr result, full),
// 0x005626E0 InitCompass (RET), 0x00563290 SetHealth (RET 4), 0x00424330 GeomRefToPtr (RET 4 via 0x00428470), 0x005C2BE0 mreset (RET, ECX = this+0x5D1),
// 0x004DFA10 operator new (__cdecl, plain RET, the caller pops 8 after both calls; loads ECX from a global before any read), 0x005A145C __ftol (ST0 -> EAX, pops ST0).
// Virtual: renderer slots 44 / 45 (no stack args) and 33 (1 arg): their class lives outside the exe (PS2: ZRender::GetSizeX/GetSizeY/GetCamera(int)), so the RET n is
// inferred from the stack balance of this function (0x00424330 pops 4, so GetCamera pops the other 4) and their EAX is NOT known to be written: they go through a naked
// thunk that preloads EAX with the sys pointer like the original. Window slots 139 (RET 4, 0x004B9E50) and 142 (RET 8, 0x004BA1E0) of ZWINOBJ/ZWINPIC (results ignored).
// Geom slot 58 (0x0043DB70 FindEvent, RET 4, full EAX on both paths, in 114 of 116 classes; ZWINOBJSPRITEHOLDER has 0x005AF1D0 = jmp [vt+4]): preloaded with EAX = r.
// LOCALS (R2): the original frame is 0x10 bytes; &L18 (8 bytes to the end of the frame) is the only address passed: v[2].
// x87: every float sequence is the original's instructions in __asm (live precision control and rounding; the REAL __ftol is called), so FNLAB_PC 24/53/64 all match.
// PS2 twin (ZOnScreenDisplay::LoadInit3, high): same sequence; PS2 offsets are +3 (packing) and its vtable offsets +4 (two dtor slots); PS2 writes a dword 1 at 0x604
// where PC writes a BYTE at 0x601. Global: 0x006A8C64 (pointer, read 9 times); address-of 0x0068F904, 0x00691774, 0x00693650, 0x006917BC (passed to FindEvent).
// Verified in the function lab (tests/lab/ZOnScreenDisplay_LoadInit3.cpp, three path-group blocks). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall LI3_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument (the callee pops it)
__declspec(naked) uint32_t __stdcall LI3_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t LI3_u(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* LI3_p(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
inline uintptr_t LI3_slot(const void* obj, unsigned slot) { return static_cast<uintptr_t>(h2::rd<uint32_t>(h2::rdp(obj, 0), slot * 4u)); }

// FILD m32 ; FSTP m32
uint32_t LI3_IntToFloat(uint32_t v) {
    uint32_t fbits;
    __asm {
        fild dword ptr [v]
        fstp dword ptr [fbits]
    }
    return fbits;
}
// f1 = s.94 * 38.0 * 0.25 (FST -> *l14); this+0x669 = ((Y.4 + Y.4) - 12.0) * 0.25; *v0 = f1 (FSTP)
void LI3_Scale(uint32_t s, uint32_t y, uint32_t self, uint32_t* l14, uint32_t* v0) {
    __asm {
        mov  eax, s
        mov  edx, y
        mov  ecx, self
        fld  dword ptr [eax + 94h]
        fmul dword ptr ds:[65D540h]
        fmul dword ptr ds:[63B62Ch]
        mov  eax, l14
        fst  dword ptr [eax]
        fld  dword ptr [edx + 4]
        fadd st(0), st(0)
        fsub dword ptr ds:[63FED8h]
        fmul dword ptr ds:[63B62Ch]
        fstp dword ptr [ecx + 669h]
        mov  eax, v0
        fstp dword ptr [eax]
    }
}
// this+0x66D = s.94 * L14 * 0.01
void LI3_Scale2(uint32_t s, uint32_t self, uint32_t l14) {
    __asm {
        mov  eax, s
        mov  ecx, self
        fld  dword ptr [eax + 94h]
        fmul dword ptr [l14]
        fmul dword ptr ds:[63BD34h]
        fstp dword ptr [ecx + 66Dh]
    }
}
// *p = __ftol(s.94 * (int)*p)
void LI3_ScaleInt(uint32_t s, uint32_t p, uint32_t ftol) {
    uint32_t r;
    __asm {
        mov  eax, s
        mov  ecx, p
        fld  dword ptr [eax + 94h]
        fimul dword ptr [ecx]
        call ftol
        mov  r, eax
    }
    h2::wr<uint32_t>(LI3_p(p), 0, r);
}
// a = __ftol((int)[179] * 0.25); FILD [1D5]; [179] = a; [1D5] = __ftol(st * 0.5)
void LI3_Last(uint32_t self, uint32_t ftol) {
    __asm {
        mov  ecx, self
        fild dword ptr [ecx + 179h]
        fmul dword ptr ds:[63B62Ch]
        call ftol
        mov  ecx, self
        fild dword ptr [ecx + 1D5h]
        mov  [ecx + 179h], eax
        fmul dword ptr ds:[63B864h]
        call ftol
        mov  ecx, self
        mov  [ecx + 1D5h], eax
    }
}
} // namespace

uint32_t __fastcall ZOnScreenDisplay_LoadInit3(void* self, void* /*edx*/) {
    uint8_t* const b = static_cast<uint8_t*>(self);
    const uint32_t me = LI3_u(self);
    {
        void* sys = h2::gp(0x006A8C64);
        void* r = h2::rdp(sys, 0x170C);
        const uint32_t a = LI3_CallEax0(LI3_slot(r, 44), LI3_u(r), LI3_u(sys));
        h2::wr<uint32_t>(self, 0x5F9, LI3_IntToFloat(a));
        sys = h2::gp(0x006A8C64);
        r = h2::rdp(sys, 0x170C);
        const uint32_t c = LI3_CallEax0(LI3_slot(r, 45), LI3_u(r), LI3_u(sys));
        void* const w = h2::rdp(self, 0x661);
        h2::wr<uint32_t>(self, 0x5FD, LI3_IntToFloat(c));
        h2::vcall<uint32_t>(w, 139, 0u);
    }
    uint32_t l14 = 0;
    {
        const uint32_t y = h2::rd<uint32_t>(h2::rdp(self, 0x659), 8) + 0x40u;
        const uint32_t s = h2::callThis<uint32_t>(0x00562860, self);
        void* const w = h2::rdp(self, 0x661);
        uint32_t v[2];
        LI3_Scale(s, y, me, &l14, &v[0]);
        v[1] = h2::rd<uint32_t>(self, 0x669);
        h2::vcall<uint32_t>(w, 142, static_cast<void*>(v), 0u);
    }
    LI3_Scale2(h2::callThis<uint32_t>(0x00562860, self), me, l14);
    h2::callThis<uint32_t>(0x005626E0, self);
    h2::callThis<uint32_t>(0x00563290, self, h2::rd<uint32_t>(self, 0x671));
    {
        static const uint32_t kRef[5] = {0x61D, 0x625, 0x62D, 0x685, 0x6C5};
        static const uint32_t kKey[5] = {0x0068F904, 0x00691774, 0x00691774, 0x00693650, 0x006917BC};
        for (int k = 0; k < 5; ++k) {
            const uint32_t ref = h2::rd<uint32_t>(self, kRef[k]);
            void* const db = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t r = h2::callThis<uint32_t>(0x00424330, db, ref);
            if (r == 0u) continue;
            const uint32_t e = LI3_CallEax1(LI3_slot(LI3_p(r), 58), r, r, LI3_u(h2::gaddr(kKey[k])));
            if (e != 0u) h2::wr<uint32_t>(self, kRef[k] + 4u, e);
        }
    }
    h2::callThis<uint32_t>(0x005C2BE0, b + 0x5D1);
    h2::wr<uint32_t>(self, 0x5F5, 0x41200000u);
    const uint32_t ftol = static_cast<uint32_t>(h2::resolveCall(0x005A145C));
    for (uint32_t i = 0; i < 23u; ++i) {
        uint32_t n = 0;
        if (i <= 0x15u) {
            n = 15;
            const uint32_t s = h2::callThis<uint32_t>(0x00562860, self);
            LI3_ScaleInt(s, me + 0x121u + 4u * i, ftol);
        } else if (i == 0x16u) {
            n = 1;
            LI3_Last(me, ftol);
        }
        uint8_t* const e = b + 0x2Cu * i;
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 8u);
        h2::wr<uint32_t>(e, 0x1D9, p);
        const uint32_t q = h2::callCdecl<uint32_t>(0x004DFA10, n * 40u);
        h2::wr<uint32_t>(h2::rdp(e, 0x1D9), 4, q);
        h2::wr<uint32_t>(h2::rdp(e, 0x1D9), 0, 0u);
        h2::wr<uint32_t>(e, 0x1ED, 0u);
        for (uint32_t k = 0, o = 0; k < n; ++k, o += 0x28u) {
            if (i == 0x16u) {
                uint8_t* t = static_cast<uint8_t*>(h2::rdp(h2::rdp(self, 0x5A1), 4));
                h2::wr<uint32_t>(t, o, 0u);
                h2::wr<uint32_t>(t, o + 4u, 0u);
                h2::wr<uint32_t>(t, o + 8u, 0u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(self, 0x5A1), 4), o + 0xCu, 0x3E800000u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(self, 0x5A1), 4), o + 0x10u, 0x3F000000u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(self, 0x5A1), 4), o + 0x14u, 0u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(self, 0x5A1), 4), o + 0x18u, 0x3F000000u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(self, 0x5A1), 4), o + 0x24u, 0xFFFFFFFFu);
            } else if (i <= 0x15u) {
                uint8_t* t = static_cast<uint8_t*>(h2::rdp(h2::rdp(e, 0x1D9), 4));
                h2::wr<uint32_t>(t, o, 0u);
                h2::wr<uint32_t>(t, o + 4u, 0u);
                h2::wr<uint32_t>(t, o + 8u, 0u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(e, 0x1D9), 4), o + 0xCu, 0u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(e, 0x1D9), 4), o + 0x10u, 0x3F800000u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(e, 0x1D9), 4), o + 0x14u, 0u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(e, 0x1D9), 4), o + 0x18u, 0x3F800000u);
                h2::wr<uint32_t>(h2::rdp(h2::rdp(e, 0x1D9), 4), o + 0x24u, 0xFFFFFFFFu);
            }
        }
        h2::wr<uint32_t>(e, 0x1DD, n);
    }
    h2::wr<uint8_t>(self, 0x601, 1);
    void* sys = h2::gp(0x006A8C64);
    void* const r = h2::rdp(sys, 0x170C);
    const uint32_t cam = LI3_CallEax1(LI3_slot(r, 33), LI3_u(r), LI3_u(sys), 0u);
    sys = h2::gp(0x006A8C64);
    const uint32_t res = h2::callThis<uint32_t>(0x00424330, h2::rdp(sys, 0x98), cam);
    h2::wr<uint32_t>(self, 0x5CD, res);
    return res;
}

} // namespace h2::impl
