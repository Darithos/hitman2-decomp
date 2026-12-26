// CCutSequenceCharacterSound_ShowText -- 0x00496770 -- character-sound subtitle display (same shape as CCutSequenceSoundStartStop_ShowText, own field offsets; the offsets in this comment are this function's): looks up the on-screen-display geometry "rOSD" and the camera "DialogCamera" in the
// scene, registers the message MSG_WRITESUBTITLE, and when the engine has a resource collection and the OSD was found, fetches the resource named by this+0xAA and sends the
// subtitle message to the OSD.
//
//   uint32_t __thiscall CCutSequenceCharacterSound_ShowText(void* this);   // RET 0 (plain ret); EAX = see below
//
//   eng = [[g_pSysInterface 0x006A8C64]+0x98]                                  (g_pSysInterface re-read before every use, as the original does)
//   scene = 0x00422270(eng)                                                     (GetSceneCom: __thiscall, RET 0, `lea eax,[ecx+0x1C4B]`)
//   ref = 0 ; scene.vf34(0x00686370 "rOSD", &ref)                               (slot 0x88/4 = 34, 2 stack args; receiver = the scene CCom: class not identified, `receiver unknown slot 34`)
//   [this+0xA2] = 0x00424330(eng, ref)                                         (GeomRefToPtr: __thiscall, RET 4)
//   same with 0x00688B2C "DialogCamera" -> [this+0xA6]
//   [this+0x9E] (word) = AX of 0x004206E0(eng, 0x00688B18 "MSG_WRITESUBTITLE", 0, 0x006886C0 "...cutsequence.cpp", 0x0D0E)   (RegisterZMsg: __thiscall, RET 16; only AX is stored)
//   if ([eng+0xAE0] != 0 && [this+0xA2] != 0) {
//       res = 0x0042A9B0([eng+0xAE0], this+0xAA, &frame[4])                    (GetResource: __thiscall, RET 8; fills the 0x204-byte frame buffer; returns res or 0)
//       if (res != 0) {
//           text = 0x0042A790(res)  ;  0x0042A7B0(res) (result unused)
//           [this+0x1AD] = 1
//           return [this+0xA2].vf72(obj, word [this+0x9E], text)              (slot 0x120/4 = 72 of the OSD object, 3 stack args, EAX = its result)
//       }
//       return res (= 0)
//   }
//   return the g_pSysInterface pointer (EAX when the early checks fail: `mov eax,[0x6A8C64]` is the last write to EAX)
//
// EAX at the RET (callers may read it): the g_pSysInterface value, 0, or the vf72 result. Callee-EAX: 0x004206E0 (SEH function, `mov ax,si` among its exits) is entered with EAX =
// the result of the second 0x00424330 and only AX is stored (preload thunk); vf72's result IS the return value and is entered with EAX = the zero-extended word (preload thunk).
// 0x00422270 / 0x00424330 (-> 0x00428470) / 0x0042A9B0 / 0x0042A790 / 0x0042A7B0 write EAX on every path (read their asm). receiver unknown slot 34 / slot 72 (the audit
// reports pop sets {0..4} / {0..3} over every class; the call pushes 2 / 3 dwords and the original's epilogue balances only when the callee pops them: mocked with 8 / 12).
// Verified in the function lab (tests/lab/CCutSequenceCharacterSound_ShowText.cpp). Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push d,c,b,a ; call edx    (__thiscall callee with 4 stack args that may return without writing AX/EAX)
__declspec(naked) uint32_t __stdcall CCSSSST_ShowText_CallEax4(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push b ; push a ; push ecx ; call [edx+0x120]   (the original's slot 72 call: obj is also the first argument)
__declspec(naked) uint32_t __stdcall CCSSSST_ShowText_V72Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        call dword ptr [edx + 0x120]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CCutSequenceCharacterSound_ShowText(void* self, void* /*edx*/) {
    uint32_t frame[0x208 / 4];                       // the original's `sub esp,0x208`: frame[0] = the geometry ref, frame[1..] = the resource buffer (0x204 bytes)
    void* sys = h2::gp(0x006A8C64);
    void* eng = h2::rdp(sys, 0x98);
    void* scene = h2::callThis<void*>(0x00422270, eng);
    frame[0] = 0;
    h2::vcall<uint32_t>(scene, 34, 0x00686370u, &frame[0]);
    const uint32_t ref1 = frame[0];
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    h2::wr<uint32_t>(self, 0xA2, h2::callThis<uint32_t>(0x00424330, eng, ref1));
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    scene = h2::callThis<void*>(0x00422270, eng);
    frame[0] = 0;
    h2::vcall<uint32_t>(scene, 34, 0x00688B2Cu, &frame[0]);
    const uint32_t ref2 = frame[0];
    sys = h2::gp(0x006A8C64);
    eng = h2::rdp(sys, 0x98);
    const uint32_t geomB = h2::callThis<uint32_t>(0x00424330, eng, ref2);
    h2::wr<uint32_t>(self, 0xA6, geomB);
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ax = CCSSSST_ShowText_CallEax4(h2::resolveCall(0x004206E0), eng, geomB, 0x00688B18u, 0u, 0x006886C0u, 0x0D0Eu);
    h2::wr<uint16_t>(self, 0x9E, (uint16_t)ax);
    sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(h2::rdp(sys, 0x98), 0xAE0) == 0) return (uint32_t)(uintptr_t)sys;
    if (h2::rd<uint32_t>(self, 0xA2) == 0) return (uint32_t)(uintptr_t)sys;
    eng = h2::rdp(sys, 0x98);
    void* const rc = h2::rdp(eng, 0xAE0);
    void* const res = h2::callThis<void*>(0x0042A9B0, rc, (uint8_t*)self + 0xAA, &frame[1]);
    if (res == nullptr) return 0u;
    const uint32_t text = h2::callThis<uint32_t>(0x0042A790, res);
    h2::callThis<uint32_t>(0x0042A7B0, res);
    void* const osd = h2::rdp(self, 0xA2);
    const uint32_t word = (uint32_t)h2::rd<uint16_t>(self, 0x9E);
    h2::wr<uint8_t>(self, 0x1AD, 1);
    return CCSSSST_ShowText_V72Eax(osd, word, word, text);
}

} // namespace h2::impl
