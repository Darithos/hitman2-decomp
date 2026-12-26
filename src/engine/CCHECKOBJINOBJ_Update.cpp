
// CCHECKOBJINOBJ_Update -- 0x004C5540 -- cameracontrol.cpp: per-frame update of an "object in object" check. flag = 0x004C5480(this) (CCHECKOBJINOBJ::Check, thiscall, plain RET, result in AL);
// when flag equals the byte this+0x72 nothing else happens (EAX = Check's EAX in full). Otherwise geom = 0x00424330(g_pSysInterface->0x98, this+0x7F) (GeomRefToPtr, thiscall, 1 stack
// argument, RET 4); a null geom ends the function (EAX = 0); else this+0x72 = flag and geom->vf70(word, this+0x73, 0) is called with word = this+0x77 (flag set) or this+0x79 (flag clear)
// (call [vtable+0x118], three stack arguments popped by the callee).
//
//   uint32_t __thiscall CCHECKOBJINOBJ_Update(void* this);       // plain RET, no stack argument
//   EAX AT THE RET: equal flag -> the EAX Check left; null geom -> 0; otherwise the result of the virtual call (a virtual callee may return without writing EAX: then EAX = the word the original
//   had loaded into EAX before the call, `xor eax,eax ; mov ax,word`) -> the virtual call goes through a naked preload thunk (EAX = the zero-extended word at the call).
//
// Slot 70 of the geometry object's vtable (receiver = GeomRefToPtr's result, a ZGEOM-family object; wide pop set {0,1,2,3,6}, this call needs 3 and its three pushes are all popped by it: no
// leftover push, rule (m) not applied; receiver class not named, see the reply line). Global: g_pSysInterface 0x006A8C64 read once, unchecked.
// Check (0x004C5480) writes EAX in full on every path (`mov eax,[esi+0x83]` first; AL-only exits come after a callee result), so a plain call suffices; the lab's mock returns random full EAX.
// Verified in the function lab (tests/lab/CCHECKOBJINOBJ_Update.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// xor eax,eax / mov ax,word -> EAX = word ; push 0 ; push ref ; push eax ; mov ecx,geom ; mov edx,[ecx] ; call [edx+0x118]
__declspec(naked) uint32_t __stdcall CHKOBJ_Call70(void* /*geom*/, uint32_t /*ref*/, uint32_t /*word*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push 0
        push dword ptr [esp + 12]
        push eax
        call dword ptr [edx + 0x118]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CCHECKOBJINOBJ_Update(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x004C5480, self);
    const uint8_t flag = static_cast<uint8_t>(r);
    if (flag == h2::rd<uint8_t>(self, 0x72)) return r;
    const uint32_t ref = h2::rd<uint32_t>(self, 0x7F);
    void* const geom = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    if (geom == nullptr) return 0;
    const uint32_t obj = h2::rd<uint32_t>(self, 0x73);
    h2::wr<uint8_t>(self, 0x72, flag);
    const uint32_t word = flag != 0 ? h2::rd<uint16_t>(self, 0x77) : h2::rd<uint16_t>(self, 0x79);
    return CHKOBJ_Call70(geom, obj, word);
}

} // namespace h2::impl
