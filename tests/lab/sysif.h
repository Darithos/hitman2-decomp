// Ready-made fixture for the global that ~540 tier-5 functions read: g_pSysInterface (0x006A8C64), a pointer to the big system-interface object.
//
//     #include "sysif.h"
//     lab::SysIf sys;                    // two blocks (the sysinterface and the engine object at sys+0x98), each with its own mock vtable
//     lab::Scene sc;
//     sc.add(self, sizeof self);
//     sys.declare(sc);                   // g_pSysInterface := &sys.blk (a Scene::globalPtr), both blocks become regions of the Scene
//     for (...) { lab::fill(c.rng, self, sizeof self); sys.fill(c.rng); /* then set the fields the branches test, e.g. lab::put32(sys.blk, 0x189C, 0) */ ... lab::Both(...); }
//
// Layout facts from the scan of the whole tier-5 queue: the offsets read through the pointer are 0x98 (the engine object: 595 uses), 0x18A0, 0x189C, 0x0 (the vtable), 0x38, 0x170C,
// 0x1704, 0x40, 0x34, 0x7E4/0x7E8, ... up to 0x193C (the time multiplier): 0x2000 bytes cover all of them. `vt` / `evt` are MockVT tables: set the slots the function calls
// (`sys.vt.set(68, ...)`); an unmocked slot logs 0xBAD0BAD0 so a stray call shows up in the call log.
#pragma once
#include "lab.h"

namespace lab {

struct SysIf {
    alignas(16) uint8_t blk[0x2000];        // the system interface object (what g_pSysInterface points at)
    alignas(16) uint8_t engine[0x2000];     // the object stored at blk+0x98 (a ZEngineDataBase); only touched by functions that dereference it themselves
    MockVT vt, evt;
    void declare(Scene& sc) { sc.add(engine, sizeof engine); sc.globalPtr(0x006A8C64, blk, sizeof blk); }
    void fill(Rng& r) {
        lab::fill(r, blk, sizeof blk);
        lab::fill(r, engine, sizeof engine);
        putp(blk, 0, vt.slot);
        putp(blk, 0x98, engine);
        putp(engine, 0, evt.slot);
    }
};

} // namespace lab
