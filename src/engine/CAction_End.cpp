// CAction_End -- 0x004897B0 -- CAction::End() (action.cpp; vtable slot at 0x0064B83C, no direct caller): end an action: tell the current action controller, unlink this action
// from its shared list, then either hand the action's state on to the follow-up action, or send the "leave" messages and finish, or flag the next running action; finally free
// the two strings of the action.
//
//   uint32_t __thiscall CAction::End(void);     // plain RET, no stack argument, ECX = this
//
//   ctrl = CActionController::GetCurrentController(false) (0x00488BD0: a REGISTER argument in CL; ECX = this with CL cleared); if (ctrl) ctrl->vf34(this);
//   list = [this+0x12C] ({count; elems[]}): remove this (count--, its slot <- the last element).
//   if (!byte [this+0x88]) { the first element e of [this+0x12C] with byte [e+0x88] set gets [e+0x90] = 3; }
//   else if ([this+0xA8] /*count2*/) {                                     // hand over to the follow-up action next = [this+0xAC]
//       byte [next+0x88] = 1; if ([this+0x94] && ctrl) ctrl->vf33(next);
//       copy {count [this+0x94]; elems [this+0x98..]} to next+0x94; [next+0x90] = 3; copy {count [this+0xA8]; elems [this+0xAC..]} to next+0xA8;
//       it = [[[this+0x6E]+0x10]+8]: if (it) { it->vf18(&pos); for (h = it->vf20(&pos); pos; h = it->vf20(&pos)) {        // it re-read before every call
//           o = SysMem::GetObject(h) (0x0040D7D0, ECX = h); if (o && [o+4] && the 7 bytes at [o+4] equal "Action\0" (0x00680E38, repe cmpsb)) [o+0x12C] = next+0xA8; } }
//   } else {
//       byte [this+0x88] = 0; [this+0x12C] = 0;
//       for (i = 0; i != [this+0x94]; i++)                                   // the count is re-read after every call
//           g = [this+0x6E]; vt = [g] (read BEFORE the next call); ref = ZEngineDataBase::GeomPtrToRef([sys+0x98], g) (0x00424310, 1 arg);
//           (vt+0x11C)([this+0x6E], [this+0x98+4i], (uint16_t)[0x006ABD36], ref);            // slot 71 of the geom, 3 args (PS2: msgLeaveItemRange)
//       m = [[sys+0x98]+0xAD8]; if (!m) return [sys+0x98];                                      // NOTE: skips the string frees below
//       r = m->vf144(0x0068808C "ActionObjects", 0);
//       if (r) { ref = GeomPtrToRef([sys+0x98], [this+0x6E]); if ([r+0x18]->vf10(ref)) r->vf131(ref); }
//       if (!byte [this+0x8F]) ZBaseGeom::SetControl([[this+0x6E]+8], 0, 2) (0x005BBFA0, RET 8);
//   }
//   if ([this+0xA4]) ZSysInterface::FreeString(sys, [this+0xA4]); r = [this+0xA0]; if (r) r = FreeString(sys, [this+0xA0]) (0x004141A0, RET 4);
//   [this+0xA4] = 0; [this+0xA0] = 0; return r;
//
// EAX at the RET: [sys+0x98] (the early return when the engine has no +0xAD8 manager), else [this+0xA0] when it is 0, else the result of FreeString 0x004141A0 (it writes all of
// EAX on every path: its first load is `mov eax,[ebx+0x1954]`, and its tail is a call of 0x005B06D0).
// Calls whose result is used with the EAX the original had at the call (callee-EAX rule, naked preload thunks below): it->vf20(&pos) (EAX = &pos, the result becomes ECX of
// 0x0040D7D0), m->vf144 (EAX = [sys+0x98]), [r+0x18]->vf10(ref) (EAX = ref). Their results only steer branches / feed calls, they do not reach our EAX directly.
// Pop counts: 0x00488BD0 RET (0 args, CL input), 0x0040D7D0 RET (0 args, ECX input), 0x00424310 (`mov ecx,[ecx+4] ; jmp 0x004283E0`, RET 4: 1 arg), 0x005BBFA0 RET 8, 0x004141A0
// RET 4; virtual slots from the PS2 twin's call shapes (CAction::End: ctrl->vf(this), ctrl->vf(next), it->vf(&pos) x2, geom->vf(elem, msg, ref), mgr->vf(name, 0), list->vf(ref),
// obj->vf(ref)) agreeing with the pushes, every push popped by the next call (no leftover push). Frame: `sub esp,0x10`; pos at [esp+0x14] is the only slot handed out:
// a 12-byte buffer here (the room from pos to the end of the original's frame).
// String compare: `repe cmpsb` over 7 bytes (ECX = 7) against the .data string at 0x00680E38, written as a byte loop through the global accessor.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read up to 5 times), the word 0x006ABD36 (re-read in every loop pass), the bytes of 0x00680E38 (address-of, compared).
// pad 0x0048988D (3 bytes `lea ecx,[ecx]`), 0x004898D9 (7 bytes `lea esp,[esp]`), 0x0048994B (1 byte `nop`), 0x0048994C (4 bytes `lea esp,[esp]`): alignment filler inside the
// loops, executed in the original, not reproduced (no effect).
// Verified in tests/lab/CAction_End.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// Virtual call with a chosen EAX at entry: obj->[vt+off](a1) with EAX = eaxIn (ECX = obj). The callee's own pops; EBX preserved.
__declspec(naked) uint32_t __fastcall CAction_End_V1Eax(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a1*/) {
    __asm {
        push ebx
        mov  ebx, dword ptr [ecx]
        add  ebx, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, edx
        call dword ptr [ebx]
        pop  ebx
        ret  8
    }
}
// The same with two stack arguments: obj->[vt+off](a1, a2).
__declspec(naked) uint32_t __fastcall CAction_End_V2Eax(const void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*off*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push ebx
        mov  ebx, dword ptr [ecx]
        add  ebx, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  eax, edx
        call dword ptr [ebx]
        pop  ebx
        ret  12
    }
}
typedef uint32_t(__thiscall* CAction_End_Vf71)(const void*, uint32_t, uint32_t, uint32_t);
} // namespace

uint32_t __fastcall CAction_End(void* self, void* /*edx*/) {
    // GetCurrentController(false): CL = 0, the rest of ECX is this (`xor cl,cl` on ECX = this).
    void* const c = reinterpret_cast<void*>(static_cast<uintptr_t>(
        h2::callThis<uint32_t>(0x00488BD0, reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) & 0xFFFFFF00u))));
    if (c) h2::vcall<uint32_t>(c, 34, self);

    if (uint8_t* list = static_cast<uint8_t*>(h2::rdp(self, 0x12C))) {
        const uint32_t n = h2::rd<uint32_t>(list, 0);
        for (uint32_t i = 0; i != n; ++i) {
            if (h2::rdp(list, 4 + 4 * i) == self) {
                const uint32_t cnt = h2::rd<uint32_t>(list, 0) - 1;
                h2::wr<uint32_t>(list, 0, cnt);
                h2::wr<uint32_t>(list, 4 + 4 * i, h2::rd<uint32_t>(list, 4 + 4 * cnt));
                break;
            }
        }
    }

    if (h2::rd<uint8_t>(self, 0x88) == 0) {
        if (uint8_t* list = static_cast<uint8_t*>(h2::rdp(self, 0x12C))) {
            const uint32_t n = h2::rd<uint32_t>(list, 0);
            for (uint32_t i = 0; i != n; ++i) {
                void* const e = h2::rdp(list, 4 + 4 * i);
                if (h2::rd<uint8_t>(e, 0x88) != 0) {
                    h2::wr<uint32_t>(e, 0x90, 3u);
                    break;
                }
            }
        }
    } else if (h2::rd<uint32_t>(self, 0xA8) != 0) {
        void* const next = h2::rdp(self, 0xAC);
        h2::wr<uint8_t>(next, 0x88, 1);
        if (h2::rd<uint32_t>(self, 0x94) != 0 && c) h2::vcall<uint32_t>(c, 33, next);
        const uint32_t n1 = h2::rd<uint32_t>(self, 0x94);
        h2::wr<uint32_t>(next, 0x94, n1);
        if (n1 != 0) {
            uint32_t i = 0;
            do {
                h2::wr<uint32_t>(next, 0x98 + 4 * i, h2::rd<uint32_t>(self, 0x98 + 4 * i));
                ++i;
            } while (i != h2::rd<uint32_t>(next, 0x94));
        }
        h2::wr<uint32_t>(next, 0x90, 3u);
        const uint32_t n2 = h2::rd<uint32_t>(self, 0xA8);
        h2::wr<uint32_t>(next, 0xA8, n2);
        const uint32_t nextList = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(next)) + 0xA8u;
        if (n2 != 0) {
            uint32_t i = 0;
            do {
                h2::wr<uint32_t>(next, 0xAC + 4 * i, h2::rd<uint32_t>(self, 0xAC + 4 * i));
                ++i;
            } while (i != h2::rd<uint32_t>(next, 0xA8));
        }
        void* it = h2::rdp(h2::rdp(h2::rdp(self, 0x6E), 0x10), 8);
        if (it) {
            uint32_t pos[3];                                     // [esp+0x14] of the original's 0x10-byte frame: 12 bytes of room
            h2::vcall<uint32_t>(it, 18, pos);
            it = h2::rdp(h2::rdp(h2::rdp(self, 0x6E), 0x10), 8);
            uint32_t h = CAction_End_V1Eax(it, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pos)), 20 * 4,
                                           static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pos)));
            while (pos[0] != 0) {
                uint8_t* const o = static_cast<uint8_t*>(reinterpret_cast<void*>(static_cast<uintptr_t>(
                    h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<void*>(static_cast<uintptr_t>(h))))));
                if (o) {
                    const uint8_t* const s = static_cast<const uint8_t*>(h2::rdp(o, 4));
                    if (s) {
                        bool same = true;
                        for (unsigned k = 0; k < 7; ++k) {           // repe cmpsb, ECX = 7: stops at the first differing byte
                            if (s[k] != h2::g<uint8_t>(0x00680E38 + k)) { same = false; break; }
                        }
                        if (same) h2::wr<uint32_t>(o, 0x12C, nextList);
                    }
                }
                it = h2::rdp(h2::rdp(h2::rdp(self, 0x6E), 0x10), 8);
                h = CAction_End_V1Eax(it, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pos)), 20 * 4,
                                      static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pos)));
            }
        }
    } else {
        uint32_t n = h2::rd<uint32_t>(self, 0x94);
        h2::wr<uint8_t>(self, 0x88, 0);
        h2::wr<uint32_t>(self, 0x12C, 0u);
        if (n != 0) {
            uint32_t i = 0;
            do {
                const uint32_t e = h2::rd<uint32_t>(self, 0x98 + 4 * i);
                void* const g = h2::rdp(self, 0x6E);
                void* const sys = h2::gp(0x006A8C64);
                void* const vt = h2::rdp(g, 0);
                const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), g);
                const uint32_t msg = h2::g<uint16_t>(0x006ABD36);
                reinterpret_cast<CAction_End_Vf71>(h2::rdp(vt, 0x11C))(h2::rdp(self, 0x6E), e, msg, ref);
                n = h2::rd<uint32_t>(self, 0x94);
                ++i;
            } while (i != n);
        }
        void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const m = h2::rdp(eng, 0xAD8);
        if (!m) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(eng));
        void* const r = reinterpret_cast<void*>(static_cast<uintptr_t>(
            CAction_End_V2Eax(m, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(eng)), 144 * 4, 0x0068808Cu, 0u)));
        if (r) {
            void* const g = h2::rdp(self, 0x6E);
            const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), g);
            if (CAction_End_V1Eax(h2::rdp(r, 0x18), ref, 10 * 4, ref) != 0) h2::vcall<uint32_t>(r, 131, ref);
        }
        if (h2::rd<uint8_t>(self, 0x8F) == 0) h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(h2::rdp(self, 0x6E), 8), 0u, 2u);
    }

    const uint32_t a4 = h2::rd<uint32_t>(self, 0xA4);
    if (a4 != 0) h2::callThis<uint32_t>(0x004141A0, h2::gp(0x006A8C64), a4);
    uint32_t ret = h2::rd<uint32_t>(self, 0xA0);
    if (ret != 0) ret = h2::callThis<uint32_t>(0x004141A0, h2::gp(0x006A8C64), ret);
    h2::wr<uint32_t>(self, 0xA4, 0u);
    h2::wr<uint32_t>(self, 0xA0, 0u);
    return ret;
}

} // namespace h2::impl
