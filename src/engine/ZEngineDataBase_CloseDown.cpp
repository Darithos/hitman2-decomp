// ZEngineDataBase::CloseDown -- 0x00421C30 -- shut the engine database down: release the sub-objects, then tail-jump into FreeSceneMemory (0x00422E20).
//
//   uint32_t __thiscall ZEngineDataBase_CloseDown(ZEngineDataBase* this);     // RET, no stack arguments; EAX = the result of 0x00422E20 (tail call)
//
// 0x004216D0(this);  0x00420070(this);                      // __thiscall, RET 0
// sys = [0x006A8C64];  o = sys->0x189C;  if (o) o.vf6();    // g_pSysInterface (global POINTER, unchecked); `mov edx,[ecx]; call [edx+0x18]`, no stack arguments
// o = [0x006A8C7C];                if (o) o.vf6();          // g_pScriptDll (global POINTER, may be null): `mov eax,[ecx]; call [eax+0x18]`, no stack arguments
// sys = [0x006A8C64] (re-read);  o = sys->0x18A0;  if (o) o.vf6();
// return 0x00422E20(this);                                  // `mov ecx,esi; pop esi; jmp 0x00422E20`: a tail call, EAX = its EAX
//
// EAX AT THE RET: the tail target's. 0x00422E20 (FreeSceneMemory) begins `push ebx; push esi; mov esi,ecx; mov ecx,[0x006A8C64]; mov eax,[ecx]; ...`, i.e. it writes the full EAX before any
// `ret`/`jmp` and never depends on its entry EAX, so the EAX the three virtual calls leave behind (the original falls through to the `jmp` with it) cannot reach the result and plain calls suffice;
// the lab mocks the tail target as a callee that writes EAX, like the real one. Arities: the virtual calls push nothing (RET 0). NOT checked by the lab: EDX at the calls, the stack depth seen by
// the tail target (a call instead of a jmp), the real callee bodies (all mocked), and that nothing hooks 0x00422E20 into a version that returns the caller's EAX (the hook layer takes the
// `entryEax` convention from the generator; FreeSceneMemory's own file documents its EAX).
// Global reads: 0x006A8C64 twice, 0x006A8C7C once (pointers; the test gives them mock blocks, the second may be null). Verified in the function lab (tests/lab/ZEngineDataBase_CloseDown.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_CloseDown(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004216D0, self);
    h2::callThis<uint32_t>(0x00420070, self);
    {
        void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
        if (o != nullptr) h2::vcall<uint32_t>(o, 6);
    }
    {
        void* const o = h2::gp(0x006A8C7C);
        if (o != nullptr) h2::vcall<uint32_t>(o, 6);
    }
    {
        void* const o = h2::rdp(h2::gp(0x006A8C64), 0x18A0);
        if (o != nullptr) h2::vcall<uint32_t>(o, 6);
    }
    return h2::callThis<uint32_t>(0x00422E20, self);
}

} // namespace h2::impl
