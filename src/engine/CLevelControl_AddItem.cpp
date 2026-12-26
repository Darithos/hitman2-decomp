// CLevelControl_AddItem -- 0x00507D20 -- levelcontrol.cpp: CLevelControl::AddItem(unsigned int ref, char const* name) (PS2 twin: the same name and shape).
// Finds an item template by name (or by the name of the geometry `ref`) in the template group(s) of the scene and adds the item to the inventory:
//   msg = eng->RegisterZMsg(0x00687324, 0, 0x0068DE9C, 0x3A6)  (0x004206E0, RET 16; eng = [g_pSysInterface+0x98], re-read before every engine call)
//   loc0 = 0; GetSceneCom(eng) (0x00422270)->vf34(0x006894B0, &loc0); group = GeomRefToPtr(eng, loc0) (0x00424330)
//   two tries: while group: if name: t = group->vf144(name, 0), ref = GeomPtrToRef(eng, t) (0x00424310)  else  t = group->vf144(GeomRefToPtr(eng, ref)->[4] ?: "<NONAME>"
//     (0x00684A94), 0); found -> break; else loc1 = 0; GetSceneCom(eng)->vf34(0x006894C0, &loc1), group = GeomRefToPtr(eng, loc1), after the 2nd try return ref-argument.
//   t->vf115(0x1007D4) (IsA, AL only): r = this->IsInInventory(t[4] ?: "<NONAME>") (0x00508340, RET 4); if (!r) { this[0x6E]->vf71(this[0x94], msg, ref);
//     r = IsInInventory(t[4] ?: "<NONAME>"); if (t->vf193() AL) AddAmmoFor(this, GeomRefToPtr(eng, r)) (0x00507F50, RET 4) } return r;
//   else t->vf115(0x1007D5) (AL): return AddAmmo(this, t) (0x00508140, RET 4);
//   else this[0x6E]->vf71(this[0x94], msg, ref); return IsInInventory(t[4] ?: "<NONAME>").
//
//   uint32_t __thiscall CLevelControl_AddItem(CLevelControl* this, uint32_t ref, const char* name);   // RET 8
//   EAX AT THE RET: the ref ARGUMENT (no group / not found: `mov eax,[esp+0x20]`, the argument slot, never rewritten on those paths) or the full EAX of 0x00508340 /
//   0x00508140 (both write all of EAX on every path: `mov eax,edi` / `xor eax,eax` before each RET 4).
// Receivers: slot 193 at 0x00507EB2 is called only after t->vf115(0x1007D4) said yes: t is a weapon TEMPLATE (ZItemTemplateWeapon, vtable 0x00649000, slot 193 = 0x00475620
// `mov al,[ecx+0xE1] ; ret`, pops 0; the prep's ZItemWeapon (pops 1) is an item, not a template, and cannot pass that test). Slots 34 / 71 / 144 / 115 pop 2 / 3 / 2 / 1
// (the pushes before each, as in the PS2 twin's calls). Receivers of vf34 (the scene com returned by 0x00422270) and vf71 (this+0x6E): receiver unknown slot 34 / slot 71.
// Global: g_pSysInterface 0x006A8C64 (pointer, read before every engine call: 8 reads on the longest path). Address-of 0x00684A94 ("<NONAME>"), 0x00687324, 0x0068DE9C,
// 0x006894B0, 0x006894C0 (passed on, not read). Size 553. Verified in the function lab (tests/lab/CLevelControl_AddItem.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
const void* AddItem_eng() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
const void* AddItem_name(const void* p) {
    const void* n = h2::rdp(p, 4);
    return n ? n : h2::gaddr(0x00684A94);
}
} // namespace

uint32_t __fastcall CLevelControl_AddItem(void* self, void* /*edx*/, uint32_t ref, const char* name) {
    uint32_t fr[3];                                        // the original's 12-byte frame: [0] / [1] the two group refs, [2] the message id
    fr[2] = h2::callThis<uint32_t>(0x004206E0, AddItem_eng(), 0x00687324u, 0u, 0x0068DE9Cu, 0x3A6u);
    const uint32_t ref0 = ref;
    void* com = h2::callThis<void*>(0x00422270, AddItem_eng());
    fr[0] = 0;
    h2::vcall<uint32_t>(com, 34, 0x006894B0u, (void*)&fr[0]);
    void* t = h2::callThis<void*>(0x00424330, AddItem_eng(), fr[0]);
    for (int tries = 0; tries < 2; ++tries) {
        void* group = t;
        if (!group) return ref0;
        if (name) {
            t = h2::vcall<void*>(group, 144, name, 0u);
            ref = h2::callThis<uint32_t>(0x00424310, AddItem_eng(), t);
        } else {
            const void* rec = h2::callThis<void*>(0x00424330, AddItem_eng(), ref);
            t = h2::vcall<void*>(group, 144, AddItem_name(rec), 0u);
        }
        if (t) {
            if (h2::vcall<uint32_t>(t, 115, 0x001007D4u) & 0xFFu) {
                uint32_t r = h2::callThis<uint32_t>(0x00508340, self, AddItem_name(t));
                if (r) return r;
                void* obj = h2::rdp(self, 0x6E);
                h2::vcall<uint32_t>(obj, 71, h2::rd<uint32_t>(self, 0x94), fr[2], ref);
                r = h2::callThis<uint32_t>(0x00508340, self, AddItem_name(t));
                if (h2::vcall<uint32_t>(t, 193) & 0xFFu) {
                    const uint32_t p = h2::callThis<uint32_t>(0x00424330, AddItem_eng(), r);
                    h2::callThis<uint32_t>(0x00507F50, self, p);
                }
                return r;
            }
            if (h2::vcall<uint32_t>(t, 115, 0x001007D5u) & 0xFFu)
                return h2::callThis<uint32_t>(0x00508140, self, t);
            void* obj = h2::rdp(self, 0x6E);
            h2::vcall<uint32_t>(obj, 71, h2::rd<uint32_t>(self, 0x94), fr[2], ref);
            return h2::callThis<uint32_t>(0x00508340, self, AddItem_name(t));
        }
        com = h2::callThis<void*>(0x00422270, AddItem_eng());
        fr[1] = 0;
        h2::vcall<uint32_t>(com, 34, 0x006894C0u, (void*)&fr[1]);
        t = h2::callThis<void*>(0x00424330, AddItem_eng(), fr[1]);
    }
    return ref0;
}

} // namespace h2::impl
