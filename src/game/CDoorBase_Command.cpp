// CDoorBase_Command -- 0x004D00B0 -- doors.cpp: CDoorBase::Command(unsigned short msg, void* data), the door's message handler (PS2 twin
// CDoorBase::Command(unsigned short, void*)). The message word is compared with the word globals 0x006AE378..0x006AE39C (the registered message ids,
// s_msgOpen .. in the PS2 names); `geom(ref)` below is 0x00424330 (ZEngineDataBase::GeomRefToPtr, __thiscall RET 4 on [g_pSysInterface+0x98]).
// First group (one of):
//   msg == [0x6AE39C] (open):  g = geom(data); if (!g || !this[0x261]) 0x004CF370(this, g) (RequestOpen) and on to the second group with the same msg word;
//     else if (0x004CF320(this, g) & 0xFF) { 0x004CF370(this, g); if (this[0x31]) 0x0048A970(this[0x31]); this[0x261] = 0; }
//     else if (g->vf115(0x200074) & 0xFF && g->vf257() == 0) {                         // slots +0x1CC / +0x404 of the geom (any class)
//       scene = 0x00422270([sys+0x98]); data_slot = 0; scene->vf34(0x00686370, &data_slot);    // +0x88: writes a geom ref into the caller's 2nd argument slot
//       g2 = geom(data_slot); g2->vf72(g2, 0x004206E0([sys+0x98], 0x0068B5E0, 0, 0x0068B438, 0x75E), 0x0068B5F0);   // +0x120, RegisterZMsg(..)
//     }  then the msg word is re-read from the caller's first argument slot;
//   msg == [0x6AE39A]: 0x004CF740(this, geom(data));   msg == [0x6AE398]: 0x004CF0D0(this).
// Second group (first match returns 0): [0x6AE396] *(int*)data = this[0x53]; [0x6AE394] 0x004D05D0(this, data); [0x6AE392] 0x004D0660(this, data);
//   [0x6AE38E] show action this[0x31] (0x0048A960), this[0x261] = 1; [0x6AE38C] 0x0048A960(this[0x2D]), 0x0048A970(this[0x31]) if set, this[0x261] = 0;
//   [0x6AE38A] pick door (see the code); [0x6AE378] this[0x4D] = 1; [0x6AE37C] this[0x49] = 0, this[0x4D] = 0; [0x6AE386] 0x004CFC90(this, data);
//   [0x6AE382] 0x004CFE70(this, data); [0x6AE384] sound stopped: data[4] vs the four sound handles this[0x1DF] / [0x1E7] / [0x1E3] / [0x1EB]
//   (0x004CF790 play, 0x00592AF0 stop); [0x6AE37E] this[0x5F] = data, 0x004CE500(this).
//
//   int __thiscall CDoorBase::Command(unsigned short msg, void* data);      // RET 8; one direct caller 0x004D0870 (a derived class's slot, this + 0x72)
//   EAX at every RET: 0 (xor eax,eax).
//
// Callee EAX: the geom's slot +0x1CC result is tested in AL and slot +0x404 in all of EAX; any class can be the receiver (a pointer from geom()), so both calls go
// through naked thunks that enter the callee with the original's EAX (the 0x004CF320 result, resp. the geom's vtable pointer). this->vf2 (+0x8) is read as a
// pointer: CDoorBase's own vtable 0x00652C98 has _purecall there; the two derived door vtables stored at their CDoorBase part (0x00652D84, 0x00652E3C) both hold
// 0x004D1800 (`mov eax,[ecx-4] ; ret`, writes EAX).
// Pop counts of the virtual calls from the original's frame: +0x1CC pops 1 and +0x404 pops 0 (the code after both reads the caller's first argument at [esp+0x14],
// i.e. the frame is balanced), +0x88 pops 2 (the next instruction reads the out value at [esp+0x18], the argument slot), +0x120 pops 3 (after 0x004206E0's RET 0x10
// took 4 of the 5 pushes the path rejoins 0x004D011C, which reads [esp+0x14]; the other site rejoins the epilogue: 4 pops + RET 8); this->vf2 pops 0.
// The original passes the ADDRESS of its own second argument slot to scene->vf34 and reads it back (rule (bb)): `&data_slot` is the parameter's own stack slot.
// Writes its own argument slot (callee-pop __thiscall).
// Size 1202. Verified in the function lab (tests/lab/CDoorBase_Command.cpp). Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = obj ; eax = eaxIn ; call fn(a)   -- a virtual method with one stack argument that may leave EAX (AL) as it found it
__declspec(naked) uint32_t __stdcall CDoorBase_Command_VEax1(uintptr_t fn, void* obj, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        ret  16
    }
}
// ecx = obj ; eax = eaxIn ; call fn()
__declspec(naked) uint32_t __stdcall CDoorBase_Command_VEax0(uintptr_t fn, void* obj, uint32_t eaxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [esp + 4]
        ret  12
    }
}
inline void* CDoorBase_Command_Engine() { return h2::rdp(h2::gp(0x006A8C64), 0x98); }
} // namespace

uint32_t __fastcall CDoorBase_Command(void* self, void* /*edx*/, uint32_t msg, uint32_t data) {
    uint8_t* const t = static_cast<uint8_t*>(self);
    uint8_t* const p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(data));   // EBP in the original: the slot itself may be overwritten below
    uint16_t m = static_cast<uint16_t>(msg);

    if (m == h2::g<uint16_t>(0x006AE39C)) {
        void* const g = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), data);
        bool reread = true;
        if (g == nullptr || h2::rd<uint8_t>(t, 0x261) == 0) {
            h2::callThis<uint32_t>(0x004CF370, t, g);
            reread = false;
        } else {
            const uint32_t can = h2::callThis<uint32_t>(0x004CF320, t, g);
            if (static_cast<uint8_t>(can) != 0) {
                h2::callThis<uint32_t>(0x004CF370, t, g);
                void* const act = h2::rdp(t, 0x31);
                if (act) h2::callThis<uint32_t>(0x0048A970, act);
                h2::wr<uint8_t>(t, 0x261, 0);
            } else {
                const uint32_t vt = h2::rd<uint32_t>(g, 0);
                const uint32_t r1 = CDoorBase_Command_VEax1(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x1CC), g, can, 0x200074u);
                if (static_cast<uint8_t>(r1) != 0) {
                    const uint32_t vt2 = h2::rd<uint32_t>(g, 0);
                    if (CDoorBase_Command_VEax0(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt2)), 0x404), g, vt2) == 0) {
                        void* const scene = h2::callThis<void*>(0x00422270, CDoorBase_Command_Engine());
                        volatile uint32_t* const slot = &data;                                     // the caller's 2nd argument slot ([esp+0x18])
                        *slot = 0;
                        const uint32_t svt = h2::rd<uint32_t>(scene, 0);
                        reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, volatile uint32_t*)>(
                            static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(svt)), 0x88)))(scene, 0x00686370u, slot);
                        const uint32_t ref = *slot;
                        void* const g2 = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), ref);
                        void* const eng = CDoorBase_Command_Engine();
                        const uint32_t gvt = h2::rd<uint32_t>(g2, 0);
                        const uint32_t zmsg = h2::callThis<uint32_t>(0x004206E0, eng, 0x0068B5E0u, 0u, 0x0068B438u, 0x75Eu);
                        reinterpret_cast<uint32_t(__thiscall*)(void*, void*, uint32_t, uint32_t)>(
                            static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(gvt)), 0x120)))(g2, g2, zmsg, 0x0068B5F0u);
                    }
                }
            }
        }
        if (reread) m = *reinterpret_cast<volatile uint16_t*>(&msg);                    // mov bx,[esp+0x14]
    } else if (m == h2::g<uint16_t>(0x006AE39A)) {
        void* const g = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), data);
        h2::callThis<uint32_t>(0x004CF740, t, g);
    } else if (m == h2::g<uint16_t>(0x006AE398)) {
        h2::callThis<uint32_t>(0x004CF0D0, t);
    }

    if (m == h2::g<uint16_t>(0x006AE396)) {                                             // get status
        h2::wr<uint32_t>(p, 0, h2::rd<uint32_t>(t, 0x53));
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE394)) { h2::callThis<uint32_t>(0x004D05D0, t, p); return 0; }
    if (m == h2::g<uint16_t>(0x006AE392)) { h2::callThis<uint32_t>(0x004D0660, t, p); return 0; }
    if (m == h2::g<uint16_t>(0x006AE38E)) {                                             // lock
        void* const act = h2::rdp(t, 0x31);
        if (act) h2::callThis<uint32_t>(0x0048A960, act);
        h2::wr<uint8_t>(t, 0x261, 1);
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE38C)) {                                             // unlock
        h2::callThis<uint32_t>(0x0048A960, h2::rdp(t, 0x2D));
        void* const act = h2::rdp(t, 0x31);
        if (act) h2::callThis<uint32_t>(0x0048A970, act);
        h2::wr<uint8_t>(t, 0x261, 0);
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE38A)) {                                             // pick door
        bool fallback = true;                                                           // 0x004D03CA
        if (h2::rd<uint32_t>(t, 0x5F) != 0 && h2::rd<uint8_t>(t, 0x261) != 0) {
            const uint32_t ref = h2::rd<uint32_t>(p, 0);
            void* const g = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), ref);
            if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x004CF320, t, g)) == 0) {
                fallback = false;
                if (h2::rd<uint8_t>(t, 0x261) != 0) {
                    const uint32_t st = h2::rd<uint32_t>(t, 0x53);
                    if (st == 0 || st == 2) {
                        void* const act = h2::rdp(t, 0x31);
                        if (act) h2::callThis<uint32_t>(0x0048A970, act);
                        void* const a2 = h2::rdp(t, 0x2D);
                        h2::wr<uint8_t>(t, 0x261, 0);
                        h2::callThis<uint32_t>(0x0048A960, a2);
                        h2::callThis<uint32_t>(0x0048A970, h2::rdp(t, 0x31));
                        h2::wr<uint8_t>(p, 4, 1);
                        return 0;
                    }
                }
                if (h2::rd<uint8_t>(p, 5) == 0) return 0;
                if (h2::rd<uint8_t>(t, 0x4D) == 0) return 0;
                const uint32_t ref2 = h2::rd<uint32_t>(p, 0);
                void* const g2 = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), ref2);
                if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x004D0570, t, g2)) == 0) return 0;
                void* const owner = h2::vcall<void*>(t, 2);                             // +0x8
                const uint32_t ovt = h2::rd<uint32_t>(owner, 0);
                const uint32_t unlocked = h2::g<uint16_t>(0x006AE388);
                reinterpret_cast<uint32_t(__thiscall*)(void*, void*, uint32_t, uint32_t)>(
                    static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ovt)), 0x120)))(owner, g2, unlocked, 0u);
                h2::callThis<uint32_t>(0x0048A960, h2::rdp(t, 0x2D));
                h2::callThis<uint32_t>(0x0048A970, h2::rdp(t, 0x31));
                void* const act = h2::rdp(t, 0x31);
                if (act) h2::callThis<uint32_t>(0x0048A970, act);
                h2::wr<uint8_t>(t, 0x261, 0);
                h2::wr<uint8_t>(t, 0x4D, 0);
                return 0;
            }
        }
        if (fallback) {
            h2::wr<uint8_t>(p, 4, 1);
            if (h2::rd<uint8_t>(t, 0x261) == 0) return 0;
            const uint32_t ref = h2::rd<uint32_t>(p, 0);
            void* const g = h2::callThis<void*>(0x00424330, CDoorBase_Command_Engine(), ref);
            if (static_cast<uint8_t>(h2::callThis<uint32_t>(0x004CF320, t, g)) == 0) return 0;
            h2::callThis<uint32_t>(0x0048A960, h2::rdp(t, 0x2D));
            h2::callThis<uint32_t>(0x0048A970, h2::rdp(t, 0x31));
        }
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE378)) { h2::wr<uint8_t>(t, 0x4D, 1); return 0; }   // picklock start
    if (m == h2::g<uint16_t>(0x006AE37C)) {                                             // picklock progress reset
        h2::wr<uint32_t>(t, 0x49, 0);
        h2::wr<uint8_t>(t, 0x4D, 0);
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE386)) { h2::callThis<uint32_t>(0x004CFC90, t, p); return 0; }
    if (m == h2::g<uint16_t>(0x006AE382)) { h2::callThis<uint32_t>(0x004CFE70, t, p); return 0; }
    if (m == h2::g<uint16_t>(0x006AE384)) {                                             // sound stopped
        const uint32_t snd = h2::rd<uint32_t>(p, 4);
        if (snd == h2::rd<uint32_t>(t, 0x1DF)) {
            if (h2::rd<uint32_t>(t, 0x1F7) != 0) return 0;
            h2::wr<uint32_t>(t, 0x203, h2::callThis<uint32_t>(0x004CF790, t, h2::rd<uint32_t>(t, 0x1EF)));
            return 0;
        }
        if (snd == h2::rd<uint32_t>(t, 0x1E7)) {
            if (h2::rd<uint32_t>(t, 0x1F7) != 0) return 0;
            h2::wr<uint32_t>(t, 0x203, h2::callThis<uint32_t>(0x004CF790, t, h2::rd<uint32_t>(t, 0x1F3)));
            return 0;
        }
        if (snd == h2::rd<uint32_t>(t, 0x1E3)) {
            if (h2::rd<uint32_t>(t, 0x1FB) != 1) return 0;
            h2::callThis<uint32_t>(0x00592AF0, t, h2::rd<uint32_t>(t, 0x203));
            return 0;
        }
        if (snd == h2::rd<uint32_t>(t, 0x1EB)) {
            if (h2::rd<uint32_t>(t, 0x1FB) != 1) return 0;
            h2::callThis<uint32_t>(0x00592AF0, t, h2::rd<uint32_t>(t, 0x203));
            return 0;
        }
        return 0;
    }
    if (m == h2::g<uint16_t>(0x006AE37E)) {                                             // set lockability
        h2::wr<uint32_t>(t, 0x5F, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));   // EBP: the argument as passed, not the slot
        h2::callThis<uint32_t>(0x004CE500, t);
    }
    return 0;
}

} // namespace h2::impl
