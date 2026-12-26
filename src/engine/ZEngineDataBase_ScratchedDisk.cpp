// ZEngineDataBase::ScratchedDisk -- 0x004234F0 -- report an unreadable disk to the global-com object and finish with a tail jump to 0x00423560.
//
//   uint32_t __fastcall ZEngineDataBase_ScratchedDisk(void);     // `void __fastcall f(void)`: no `this`, no stack arguments, plain RET; EAX = the result of 0x00423560 (tail call)
//
// eng = [0x006A8C64]->0x98;                                    // g_pSysInterface (global POINTER, unchecked), the engine object; ECX = eng from here on
// com = 0x00422260(eng);                                       // GetGlobalCom (`mov eax,[0x006A8C84]; ret`: writes EAX, leaves ECX alone), vtable pointer read NOW: vt = [com]
// name = 0x0041D090(eng);                                      // GetSceneName (`add ecx,0xBB7; jmp 0x005B3060`), __thiscall with no stack arguments: ECX is still eng
// com.vf16(0x006849B0, name, 0xC);                             // `call [edi+0x40]` with vt from above; the `push 0xC` before GetSceneName stays on the stack and is the THIRD argument (RET 0xC), result dead
// 0x0041CD80([[0x006A8C64]+0x98]);                             // global re-read each time; __thiscall, RET 0
// 0x0041CC70([[0x006A8C64]+0x98], 0x00684998);                 // __thiscall, 1 stack argument, RET 4
// sys = [0x006A8C64];  return 0x00423560(sys->0x98);           // `mov eax,[0x006A8C64]; mov ecx,[eax+0x98]; ... jmp 0x00423560`: a tail call; EAX = sys at the jump, ECX = engine
//
// EAX AT THE RET (callee-EAX): the tail target's, with entry EAX = `sys` (the pointer loaded by `mov eax,[0x006A8C64]`, nothing writes EAX after it): a target that returns without writing EAX would
// hand `sys` back, so the tail call goes through a naked thunk preloading ECX/EAX (the lab mock is a naked pass-through returning its entry EAX half of the time). The earlier results are dead.
// The original relies on 0x00422260 not clobbering ECX (the engine pointer stays in ECX across that call): the lab mock for it preserves ECX/EDX, and so do the real bytes.
// Arities: see above (the slot-16 call receives 3 stack arguments: 0x006849B0, name, 0xC).
// Global reads: 0x006A8C64 four times (pointer; the test gives it a mock block). NOT checked by the lab: EDX at the calls, the stack depth seen by 0x00423560 (a call instead of a jmp), the callee bodies.
// Verified in the function lab (tests/lab/ZEngineDataBase_ScratchedDisk.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; call fn      (original __thiscall callee without stack arguments, RET 0; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall ScratchedDisk_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_ScratchedDisk(void* /*ecx*/, void* /*edx*/) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00422260, eng)));
    const uint32_t vt = h2::rd<uint32_t>(com, 0);                                                      // mov edi,[esi]: read before the name call
    const uint32_t name = h2::callThis<uint32_t>(0x0041D090, eng);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x40);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(com, bits(h2::gaddr(0x006849B0)), name, 0xCu);
    h2::callThis<uint32_t>(0x0041CD80, h2::rdp(h2::gp(0x006A8C64), 0x98));
    h2::callThis<uint32_t>(0x0041CC70, h2::rdp(h2::gp(0x006A8C64), 0x98), bits(h2::gaddr(0x00684998)));
    void* const sys = h2::gp(0x006A8C64);
    return ScratchedDisk_Call0(h2::resolveCall(0x00423560), bits(h2::rdp(sys, 0x98)), bits(sys));
}

} // namespace h2::impl
