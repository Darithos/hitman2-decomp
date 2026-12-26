// ZPlayer::SolveActiveMovement -- 0x0045DA80 -- zplayer.cpp: finds, among the movement objects registered at [this+0x9B9 + 4*i] (count [this+0x9B5], searched from the last to the first), the first
// one that accepts (a1, a2, this+0x591) (vf3, +0xC, 3 args, AL) and makes it the active one; always ends by selecting the current movement [this+0x9B1] through this->vf386.
//   if (0x0045D830(this) & 0xFF) return this->vf386(1);                     // plain-RET thiscall, AL = bool; vf386 = +0x608 (1 arg)
//   for (i = [this+0x9B5]; i != 0; --i) { o = [this + 4*i + 0x9B9]; if (o && (o->vf3(a1, a2, this + 0x591) & 0xFF)) { found; break } }
//   if found { m = this->vf386([this+0x9B1]);  if (m->vf2() & 0xFF) { this->vf386([this+0x9B1])->vf5();  this->vf387(i);  this->vf386([this+0x9B1])->vf4(); } }
//   return this->vf386([this+0x9B1]);
//
//   uint32_t __thiscall ZPlayer_SolveActiveMovement(void* this, uint32_t a1, uint32_t a2);   // RET 8
//   EAX at the RET = the result of the LAST vf386 call, which the original enters with EAX = [this] (the vtable pointer; arg 1 on the early path, [this+0x9B1] at the end): a slot that writes
//   only part of EAX hands that back, so every vf386 call goes through a naked preload thunk (V = EAX is the vtable pointer, A = EAX is the argument [this+0x9B1], as at the other three calls whose
//   results are used as object pointers). The lab mock of slot 386 is a naked pass-through. All other results are only tested through AL (vf3, vf2, 0x0045D830) or ignored (vf387, vf5, vf4).
//   receiver: this = ZPlayer (slot 387 pops 1 argument there; it pops 2 in ZActor, which is not a base of the receiver here: the rule (m) candidate is discharged by the receiver being the own class);
//   slots 3 / 2 / 5 / 4 are on movement objects of unidentified classes (`receiver unknown slot 3 / 2 / 5 / 4`).
//   Fields (odd offsets): [0x591] inline data (its address is passed), [0x9B1] current movement id, [0x9B5] count, [0x9B9 + 4*i] movement object pointers (1-based, so the first is at 0x9BD).
// Verified in the function lab (tests/lab/ZPlayer_SolveActiveMovement.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// this->vf386(arg) (+0x608), entered with EAX = eaxIn: the original has either [this] (V) or the argument itself (A) in EAX at its calls.
__declspec(naked) uint32_t __stdcall ZPlayer_SolveActiveMovement_Vf386(void* /*self*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x608]
        ret  12
    }
}
inline uint32_t vtableOf(void* self) { return h2::rd<uint32_t>(self, 0); }
} // namespace

uint32_t __fastcall ZPlayer_SolveActiveMovement(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if ((h2::callThis<uint32_t>(0x0045D830, self) & 0xFFu) != 0) return ZPlayer_SolveActiveMovement_Vf386(self, 1u, vtableOf(self));
    uint32_t i = h2::rd<uint32_t>(self, 0x9B5);
    if (i != 0) {
        bool found = false;
        do {
            void* const o = h2::rdp(self, 0x9B9 + 4 * i);
            if (o != nullptr) {
                const uint32_t ok = h2::vcall<uint32_t>(o, 3, a1, a2, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x591u);
                if ((ok & 0xFFu) != 0) { found = true; break; }
            }
            --i;
        } while (i != 0);
        if (found) {
            const uint32_t cur0 = h2::rd<uint32_t>(self, 0x9B1);
            void* const m = reinterpret_cast<void*>(static_cast<uintptr_t>(ZPlayer_SolveActiveMovement_Vf386(self, cur0, cur0)));
            if ((h2::vcall<uint32_t>(m, 2) & 0xFFu) != 0) {
                const uint32_t cur1 = h2::rd<uint32_t>(self, 0x9B1);
                void* const m2 = reinterpret_cast<void*>(static_cast<uintptr_t>(ZPlayer_SolveActiveMovement_Vf386(self, cur1, vtableOf(self))));
                h2::vcall<uint32_t>(m2, 5);
                h2::vcall<uint32_t>(self, 387, i);
                const uint32_t cur2 = h2::rd<uint32_t>(self, 0x9B1);
                void* const m3 = reinterpret_cast<void*>(static_cast<uintptr_t>(ZPlayer_SolveActiveMovement_Vf386(self, cur2, cur2)));
                h2::vcall<uint32_t>(m3, 4);
            }
        }
    }
    return ZPlayer_SolveActiveMovement_Vf386(self, h2::rd<uint32_t>(self, 0x9B1), vtableOf(self));
}

} // namespace h2::impl
