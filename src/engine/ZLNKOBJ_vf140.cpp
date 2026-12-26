// ZLNKOBJ vtable slot 140 -- 0x0047E090 -- when `obj` is non-null: optionally scale the float argument by the object's int span, let vf155 answer for `obj`, and push the answer and the
// arguments into the entry queue of this->0x6C (0x006133E0).
//
//   uint32_t __thiscall ZLNKOBJ_vf140(ZLNKOBJ* this, ZObj* obj, float scale, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX: see below
//
// if (!obj) return 0;
// if ((uint8_t)a4 == 0) scale = (float)((int)(obj->0x64 - obj->0x60) * scale);          // FILD dword; FMUL float; FSTP float (x87: the int is converted exactly, product rounded to the stored float)
// r = this.vf155(obj);                                                                   // ONE stack argument: the call's stack discipline (RET 4) leaves the other four pushed values
// return callThis(0x006133E0, this->0x6C, r, obj, scale, a3, a5);                         // as the args of the next call: (r, obj, scale, a3, a5), RET 0x14
//
// EAX AT THE RET: obj == 0 -> EAX = 0 (the null argument itself). Otherwise EAX is 0x006133E0's: that callee returns a pointer when it stores the entry, but when its queue is full
// (`cmp edx,4; je ret`) it returns WITHOUT writing EAX, i.e. with the EAX it was entered with = the vf155 result r (nothing touches EAX between `call [edx+0x26c]` and the call). A C++
// call cannot choose EAX, so the call goes through a small naked thunk that loads ECX and EAX and pushes the five arguments (CallThisEax5). `scale` is carried as raw bits (it is
// forwarded untouched when a4's low byte is non-zero, so a signalling NaN keeps its payload).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf140.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// __thiscall original with five stack arguments (args[0] is the first C argument, pushed last) and EAX preloaded:
//   push args[4..0] ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   (the callee pops the five arguments)
__declspec(naked) uint32_t __stdcall CallThisEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, const uint32_t* args) {
    __asm {
        mov  edx, [esp + 16]
        push dword ptr [edx + 16]
        push dword ptr [edx + 12]
        push dword ptr [edx + 8]
        push dword ptr [edx + 4]
        push dword ptr [edx]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        call dword ptr [esp + 24]
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLNKOBJ_vf140(void* self, void* /*edx*/, void* obj, uint32_t scaleBits, uint32_t a3, uint32_t a4, uint32_t a5) {
    if (obj == nullptr) return 0u;
    if ((a4 & 0xFFu) == 0) {
        const int32_t span = static_cast<int32_t>(rd<uint32_t>(obj, 0x64) - rd<uint32_t>(obj, 0x60));
        float scale;
        std::memcpy(&scale, &scaleBits, sizeof scale);
        const double product = static_cast<double>(span) * static_cast<double>(scale);   // FILD ; FMUL float [scale]
        const float stored = static_cast<float>(product);                               // FSTP float
        std::memcpy(&scaleBits, &stored, sizeof stored);
    }
    const uint32_t r = h2::vcall<uint32_t>(self, 155, obj);
    const uint32_t args[5] = {r, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), scaleBits, a3, a5};
    return CallThisEax5(h2::resolveCall(0x006133E0), rd<uint32_t>(self, 0x6C), r, args);
}

} // namespace h2::impl
