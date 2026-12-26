// FUN_005508f0 -- 0x005508F0 -- (optionsmenu.cpp; direct callers OnWindowOpen 0x00550764 and OnSliderChange 0x0055041F): walk the option controls of the menu
// ([this+0x6E] = a list object; first node [list+8], next node through list->vf21(&node)) and, for every node that has the 0x100034 flag (ZBaseGeom 0x005BDB40),
// set its control ESI = [node+0x54] from the current options object (sys->vf26()) according to the control's kind (ctrl->vf188(), a switch over 1..6 through
// the jump table at 0x00550B90); then, when the argument byte is set, record the control's value in [this+0xA0+4*kind] and set bit `kind` of [this+0x9C];
// when byte [this+0xE4] is set, send this->vf45(GeomPtrToRef(engine, ctrl), ctrl->vf208()). Byte [this+0x96] is 0 during the walk and 1 afterwards.
//
//   uint32_t __thiscall FUN_005508f0(uint8_t store);     // RET 4, ECX = this
//
//   opt = sys->vf26();  sel = 0; if ([sys+0x189C]) sel = [sys+0x189C]->vf134();         // g_pSysInterface re-read before every use
//   a = opt->vf19(0x00692D90); cur = 0; if ([sys+0x189C]) cur = [sys+0x189C]->vf135(a);
//   list = [this+0x6E]; byte [this+0x96] = 0; node = [list+8];
//   while (node) {
//       send = byte [this+0xE4] != 0;
//       if (node->HasFlag(0x100034) (0x005BDB40, AL)) {
//           c = [node+0x54];
//           switch (c->vf188()) {
//             case 1: c->vf209([opt+0xEC], 1); case 2: c->vf209([opt+0xF0], 1); case 3: c->vf209([opt+0xE8], 1);
//             case 4: a = opt->vf19(0x00692D90); e = 0; if ([sys+0x189C]) e = [sys+0x189C]->vf137(a);
//                     if ((int)sel <= 1) c->vf176(); else c->vf206(0, sel - 1); c->vf209(e, 1);
//             case 5: if (cur && byte [cur+0xC8]) { c->vf175(); c->vf209(byte [opt+0xFF], 1); } else { c->vf209(0, 1); c->vf176(); }
//             case 6: if (!cur) c->vf176(); else { c->vf206(3, [cur+0xC4]); if ((int)[opt+0xFB] <= (int)[cur+0xC4]) c->vf209([opt+0xFB], 1);
//                     else c->vf209([cur+0xC4], 1); }                                     // [cur+0xC4] re-read after vf206
//             default: ;
//           }
//           if (store) { v = c->vf208(); [this+0xA0+4*c->vf188()] = v; [this+0x9C] |= 1 << (c->vf188() & 31); }
//           if (send) { vt = [this] (read before the calls); v = c->vf208(); this->vt45(GeomPtrToRef([sys+0x98], c), v); }
//       }
//       [this+0x6E]->vf21(&node);                                                          // re-read [this+0x6E]; writes the next node
//   }
//   byte [this+0x96] = 1;
//
// EAX at the RET: [this+0x6E] (the list pointer) when the first node is 0, else the result of the last list->vf21(&node). That call is made through a naked preload
// thunk with EAX = &node, as the original (`lea eax,[esp+0x18] ; push eax ; call [edx+0x54]`), so a callee that does not write EAX returns the same (callee-EAX rule).
// Pop counts: 0x005BDB40 RET 4 (ECX = node, defines only AL; only AL is tested); 0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0` (RET 4: 1 arg). The nested call
// `push v ; push c ; call 0x00424310 ; push eax ; call [ebp+0xB4]` is this->vf45(ref, v): 0x00424310 pops its one argument (direct, RET 4), vf45 pops two.
// Virtual slots (slot = displacement / 4 from the vtable pointer stored at [obj]): sys 26 (0), [sys+0x189C] 134 (0) / 135 (1) / 137 (1), opt 19 (1), control 188 (0) /
// 209 (2) / 176 (0) / 206 (2) / 175 (0) / 208 (0), this 45 (2), list 21 (1). The receivers of the control slots are not identified (a menu control through [node+0x54]):
// their pop counts are taken from the original's frame, which reads its locals and the argument at fixed ESP offsets after every one of these calls (the case
// blocks all join at 0x00550AA7 `mov al,[esp+0x24]` with 4 pushes; the loop reads [esp+0x18] / [esp+0x14] again), so each call pops exactly what was pushed for it.
// Jump table at 0x00550B90 (6 entries: 0x005509BC, 0x005509D4, 0x005509EC, 0x00550A04, 0x00550A61, 0x00550B4F) written as a switch.
// Globals: g_pSysInterface 0x006A8C64 (pointer, read at 5 places, re-read every time as the original); address-of 0x00692D90 (passed to opt->vf19).
// Verified in tests/lab/FUN_005508f0.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// list->vf21(pNode) with EAX = pNode at entry (as the original); returns the callee's EAX.
__declspec(naked) uint32_t __fastcall FUN_005508f0_Next(void* /*list*/, uint32_t* /*pNode*/) {
    __asm {
        mov  eax, edx
        push edx
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 54h]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005508f0(void* self, void* /*edx*/, uint32_t store) {
    void* const opt = h2::vcall<void*>(h2::gp(0x006A8C64), 26);
    uint32_t sel = 0;
    if (void* const m = h2::rdp(h2::gp(0x006A8C64), 0x189C)) sel = h2::vcall<uint32_t>(m, 134);
    const uint32_t a0 = h2::vcall<uint32_t>(opt, 19, h2::gaddr(0x00692D90));
    void* cur = nullptr;
    if (void* const m = h2::rdp(h2::gp(0x006A8C64), 0x189C)) cur = h2::vcall<void*>(m, 135, a0);
    void* const list = h2::rdp(self, 0x6E);
    h2::wr<uint8_t>(self, 0x96, 0);
    uint32_t node = h2::rd<uint32_t>(list, 8);
    uint32_t eax = (uint32_t)(uintptr_t)list;
    while (node != 0) {
        const bool send = h2::rd<uint8_t>(self, 0xE4) != 0;
        if ((h2::callThis<uint32_t>(0x005BDB40, (void*)(uintptr_t)node, 0x100034u) & 0xFFu) != 0) {
            void* const c = h2::rdp((void*)(uintptr_t)node, 0x54);
            switch (h2::vcall<uint32_t>(c, 188)) {
            case 1:
                h2::vcall<uint32_t>(c, 209, h2::rd<uint32_t>(opt, 0xEC), 1u);
                break;
            case 2:
                h2::vcall<uint32_t>(c, 209, h2::rd<uint32_t>(opt, 0xF0), 1u);
                break;
            case 3:
                h2::vcall<uint32_t>(c, 209, h2::rd<uint32_t>(opt, 0xE8), 1u);
                break;
            case 4: {
                const uint32_t a = h2::vcall<uint32_t>(opt, 19, h2::gaddr(0x00692D90));
                uint32_t e = 0;
                if (void* const m = h2::rdp(h2::gp(0x006A8C64), 0x189C)) e = h2::vcall<uint32_t>(m, 137, a);
                if ((int32_t)sel <= 1)
                    h2::vcall<uint32_t>(c, 176);
                else
                    h2::vcall<uint32_t>(c, 206, 0u, sel - 1);
                h2::vcall<uint32_t>(c, 209, e, 1u);
                break;
            }
            case 5:
                if (cur != nullptr && h2::rd<uint8_t>(cur, 0xC8) != 0) {
                    h2::vcall<uint32_t>(c, 175);
                    h2::vcall<uint32_t>(c, 209, (uint32_t)h2::rd<uint8_t>(opt, 0xFF), 1u);
                } else {
                    h2::vcall<uint32_t>(c, 209, 0u, 1u);
                    h2::vcall<uint32_t>(c, 176);
                }
                break;
            case 6:
                if (cur == nullptr) {
                    h2::vcall<uint32_t>(c, 176);
                } else {
                    h2::vcall<uint32_t>(c, 206, 3u, h2::rd<uint32_t>(cur, 0xC4));
                    const int32_t lim = h2::rd<int32_t>(opt, 0xFB);
                    const int32_t have = h2::rd<int32_t>(cur, 0xC4);
                    h2::vcall<uint32_t>(c, 209, (uint32_t)(lim <= have ? lim : have), 1u);
                }
                break;
            default:
                break;
            }
            if ((uint8_t)store != 0) {
                const uint32_t v = h2::vcall<uint32_t>(c, 208);
                const uint32_t k = h2::vcall<uint32_t>(c, 188);
                h2::wr<uint32_t>(self, 0xA0 + 4 * k, v);
                const uint32_t b = h2::vcall<uint32_t>(c, 188);
                h2::wr<uint32_t>(self, 0x9C, h2::rd<uint32_t>(self, 0x9C) | (1u << (b & 31)));
            }
            if (send) {
                void* const vt = h2::rdp(self, 0);
                const uint32_t v = h2::vcall<uint32_t>(c, 208);
                const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), c);
                typedef uint32_t(__thiscall * Vf45)(void*, uint32_t, uint32_t);
                ((Vf45)h2::rdp(vt, 0xB4))(self, ref, v);
            }
        }
        eax = FUN_005508f0_Next(h2::rdp(self, 0x6E), &node);
    }
    h2::wr<uint8_t>(self, 0x96, 1);
    return eax;
}

} // namespace h2::impl
