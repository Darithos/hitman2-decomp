// StateExport -- a read-only "what is going on in the game" feed for an automated player.
//
// A worker thread writes h2re_state.json (next to hitman2.exe) every [bot] StateMs, as ONE JSON object, via a temp file + MoveFileExA(REPLACE_EXISTING),
// so a reader never sees half a file. Everything is read with raw field reads under SEH (__try/__except): the thread never calls a game function,
// never writes game memory and never takes a game lock, so it cannot change behaviour; a freed/garbage pointer costs one caught fault and a skipped field.
//
// h2re.ini, section [bot] (hot-reloaded every 500 ms):
//   StateExport=0|1      master switch (default 0: the thread idles and writes nothing)
//   StateMs=200          write period, 50..5000
//   StateNpcs=12         at most this many NPCs (nearest first), 1..64
//   StateForward=-z      which LOCAL axis of the hero is "forward": -z | z | x | -x   (-z: code evidence, FUN_0051E4C0 measures atan2(local.x, -local.z); see docs/BOT_STATE.md)
//   StateRaw=0           N > 0: add a hex dump ("raw") of the object fields (ZActor+0x530..0x7B5 for the N nearest NPCs, ZHITMAN2+0xB61..0x1263 for the hero)
//                        so state flags (alert / crouch / disguise ...) can be found by diffing two snapshots. Development aid, makes the file ~2 KB per object bigger.
//   StateRightSign=1     1 / -1: sign of "bearing". Measured in the game: with 1, bearing and vel_right are
//                        POSITIVE TO THE LEFT and yaw falls when turning right.
//
// All offsets and the evidence for each are in docs/BOT_STATE.md. Short version:
//   registry   EDB = *(g_pSysInterface 0x6A8C64 + 0x98)  (ZEngineDataBase);  M = *(EDB+4)  (entity manager, also the AllocEntity allocator).
//              Every ZGEOM owns a 0x70-byte NODE (ZGEOM+8; node+0x54 = the ZGEOM back, ZGEOM+0 = vtable). Nodes live in two places
//              (ZEngineDataBase::GeomRefToPtr 0x424330 -> 0x428470 -> 0x428400, GeomPtrToRef 0x424310 -> 0x4283E0 -> 0x428370, CreateGeoms 0x41E5B0):
//              STATIC  nodes of the scene file: array at S = *(*(M+0x14)+4), count N = dword at M+0x61, stride 0x70, node+0x3C bit 0x4000000 = slot free;  ref = offset | 0x40000000
//              DYNAMIC nodes: table = *(M+0xC) (node pointers), V = *(M+8) (handle pool), index = ref & *(V+0x10)
//   transform  node+0x00 float[9] rotation, node+0x24 float[3] position, node+0x50 parent node (ZGEOM vf33/34 -> 0x5BD0E0 / 0x5BD700).
//              The 3x3 is stored with REVERSED rows: identity is row0=(0,0,1) row1=(0,1,0) row2=(1,0,0), so row2 = image of local X, row1 = Y, row0 = Z.
//   ZActor     +0x54B = body {pos[3] @+0, 3x3 @+0xC} (ZActor vf32..37), +0x574 = alive flag (ctor 1, "Die" ZActor_vf380 clears it, ZActor_vf382 sets it)
//   hero       ZHITMAN2 (vtable 0x658B60): hp +0xD72, max +0xD76;  ZLNKWHANDS hands: left at +0x30C, right at +0x374, each {item ref @+0x51, has-item byte @+0x55}
//   items      ZItem +0x60 = template ref, ZItemWeapon +0x92 = loaded ammo item ref, ZItemAmmo +0x82 = rounds
//   mode       EDB +0xB9C paused, +0xBA9 scene change pending, +0xBAA loading, +0xBB7 -> char* scene name, +0x5D0F scene depth
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "h2/hero.h"
#include "h2/hook.h"
#include "h2/ini.h"

namespace {

// ----------------------------------------------------------------------------------------------------------------------------------------------
// constants (docs/BOT_STATE.md has the evidence)
// ----------------------------------------------------------------------------------------------------------------------------------------------
constexpr uintptr_t kSysInterface = 0x006A8C64;     // ZSysInterface* g_pSysInterface
constexpr uintptr_t kEdbOff       = 0x98;           // g_pSysInterface -> ZEngineDataBase
constexpr uint32_t  kVtActor      = 0x006475F0;     // ZActor
constexpr uint32_t  kVtTrackLnk   = 0x00657910;     // ZTRACKLNKHM2 (the character class: guards, civilians, targets)
constexpr uint32_t  kVtHero       = 0x00658B60;     // ZHITMAN2
constexpr uint32_t  kVtAmmo       = 0x00649A08;     // ZItemAmmo

struct ClassRow { uint32_t vt; const char* name; };
const ClassRow kClasses[] = {
#include "StateExportClasses.inc"
};

const char* ClassName(uint32_t vt) {
    size_t lo = 0, hi = sizeof(kClasses) / sizeof(kClasses[0]);
    while (lo < hi) {
        const size_t mid = (lo + hi) / 2;
        if (kClasses[mid].vt == vt) return kClasses[mid].name;
        if (kClasses[mid].vt < vt) lo = mid + 1; else hi = mid;
    }
    return nullptr;
}

bool IsUserPtr(uintptr_t p) { return p >= 0x10000 && p < 0x7FFF0000 && (p & 3) == 0; }
bool Finite(float f) { return std::isfinite(f) && std::fabs(f) < 1.0e7f; }

// ----------------------------------------------------------------------------------------------------------------------------------------------
// fault-safe primitives: plain-old-data only (no C++ objects in a function with __try)
// ----------------------------------------------------------------------------------------------------------------------------------------------
bool SafeCopy(void* dst, uintptr_t src, size_t n) {
    __try { memcpy(dst, reinterpret_cast<const void*>(src), n); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
template <class T> bool Rd(uintptr_t a, T* out) { return SafeCopy(out, a, sizeof(T)); }

// copy a printable C string (<= max-1 chars) through a char* stored at `ptrAddr`; returns false when the pointer is bad
bool SafeCStrAt(uintptr_t ptrAddr, char* out, size_t max) {
    out[0] = 0;
    uintptr_t p = 0;
    if (!Rd(ptrAddr, &p) || p < 0x10000 || p >= 0x7FFF0000) return false;
    __try {
        size_t i = 0;
        for (; i + 1 < max; ++i) {
            const unsigned char c = *reinterpret_cast<const unsigned char*>(p + i);
            if (c < 0x20 || c > 0x7E) break;
            out[i] = static_cast<char>(c);
        }
        out[i] = 0;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { out[0] = 0; return false; }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// the entity registry (node table)
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct Reg {
    bool      ok    = false;
    uintptr_t edb   = 0;
    uintptr_t table = 0;            // dynamic node table
    uint32_t  mask  = 0;
    uintptr_t sbase = 0;            // static node array
    uint32_t  scount = 0;           // number of 0x70-byte static nodes (0 = unknown)
};

Reg GetReg() {
    Reg r;
    uintptr_t sys = 0, edb = 0, mgr = 0, pool = 0, table = 0;
    uint32_t mask = 0;
    if (!Rd(kSysInterface, &sys) || !IsUserPtr(sys)) return r;
    if (!Rd(sys + kEdbOff, &edb) || !IsUserPtr(edb)) return r;
    if (!Rd(edb + 4, &mgr) || !IsUserPtr(mgr)) return r;
    if (!Rd(mgr + 8, &pool) || !IsUserPtr(pool)) return r;
    if (!Rd(mgr + 0xC, &table) || !IsUserPtr(table)) return r;
    if (!Rd(pool + 0x10, &mask)) return r;
    if (mask < 0xFF || mask > 0x3FFFFF || ((mask + 1) & mask) != 0) return r;      // must look like (power of two) - 1
    r.ok = true; r.edb = edb; r.table = table; r.mask = mask;
    uintptr_t holder = 0, sbase = 0; uint32_t cnt = 0;                  // static part: optional, the dynamic table alone still works
    if (Rd(mgr + 0x14, &holder) && IsUserPtr(holder) && Rd(holder + 4, &sbase) && IsUserPtr(sbase) && Rd(mgr + 0x61, &cnt) && cnt >= 1 && cnt <= 0x200000) {
        r.sbase = sbase; r.scount = cnt;
    }
    return r;
}

// node pointer -> owning ZGEOM, verified by the back link (geom+8 == node); *vt = the geom's vtable
bool NodeToGeom(uintptr_t node, uintptr_t* geom, uint32_t* vt) {
    if (!IsUserPtr(node)) return false;
    __try {
        const uintptr_t g = *reinterpret_cast<const uintptr_t*>(node + 0x54);
        if (!IsUserPtr(g)) return false;
        if (*reinterpret_cast<const uintptr_t*>(g + 8) != node) return false;
        *vt = *reinterpret_cast<const uint32_t*>(g);
        *geom = g;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ZEngineDataBase::GeomRefToPtr, without the generation check (we only have the ref's index bits): 0 when the slot is empty / stale-looking
uintptr_t RefToGeom(const Reg& reg, uint32_t ref, uint32_t* vtOut = nullptr) {
    if (!reg.ok || ref == 0) return 0;
    uint32_t node = 0;
    if (ref & 0x40000000u) {                                                    // static node: offset into the scene's node array
        const uint32_t off = ref & 0x3FFFFFFFu;
        if (!reg.sbase || off % 0x70 != 0 || off / 0x70 >= reg.scount) return 0;
        uint32_t flags = 0;
        if (!Rd(reg.sbase + off + 0x3C, &flags) || (flags & 0x4000000u)) return 0;     // slot free
        node = static_cast<uint32_t>(reg.sbase + off);
    } else if (!Rd(reg.table + static_cast<uintptr_t>(ref & reg.mask) * 4, &node)) {
        return 0;
    }
    uintptr_t g = 0; uint32_t vt = 0;
    if (!NodeToGeom(node, &g, &vt) || !ClassName(vt)) return 0;
    if (vtOut) *vtOut = vt;
    return g;
}

struct Ent { uintptr_t geom = 0; uintptr_t node = 0; uint32_t vt = 0; };

struct Scan {
    std::vector<Ent>  actors;                       // ZActor / ZTRACKLNKHM2
    std::vector<Ent>  heroes;                       // ZHITMAN2
    std::map<std::string, int> histogram;           // class -> count (diagnostics)
    int  geoms  = 0;
    int  chunksLost = 0;
};

void Classify(uint32_t node, Scan& out) {
    uintptr_t g; uint32_t vt;
    if (!NodeToGeom(node, &g, &vt)) return;
    const char* cn = ClassName(vt);
    if (!cn) return;
    ++out.geoms;
    ++out.histogram[cn];
    Ent e; e.geom = g; e.node = node; e.vt = vt;
    if (vt == kVtActor || vt == kVtTrackLnk) out.actors.push_back(e);
    else if (vt == kVtHero)                  out.heroes.push_back(e);
}

void ScanRegistry(const Reg& reg, Scan& out) {
    // static nodes: records of 0x70 bytes; only +0x3C (flags, bit 0x4000000 = free) and +0x54 (owner geom) matter
    if (reg.sbase && reg.scount) {
        static std::vector<uint8_t>& sbuf = *new std::vector<uint8_t>(0x70 * 2048);      // leaked on purpose: no static destructor can race the worker at unload
        for (uint32_t base = 0; base < reg.scount; base += 2048) {
            const uint32_t n = std::min<uint32_t>(2048, reg.scount - base);
            if (!SafeCopy(sbuf.data(), reg.sbase + static_cast<uintptr_t>(base) * 0x70, static_cast<size_t>(n) * 0x70)) { ++out.chunksLost; continue; }
            for (uint32_t i = 0; i < n; ++i) {
                const uint8_t* rec = sbuf.data() + static_cast<size_t>(i) * 0x70;
                uint32_t flags, owner;
                memcpy(&flags, rec + 0x3C, 4); memcpy(&owner, rec + 0x54, 4);
                if ((flags & 0x4000000u) || owner == 0) continue;
                Classify(static_cast<uint32_t>(reg.sbase) + (base + i) * 0x70, out);
            }
        }
    }
    static std::vector<uint32_t>& chunk = *new std::vector<uint32_t>(16384);
    const uint64_t total = std::min<uint64_t>(static_cast<uint64_t>(reg.mask) + 1, 0x400000);
    for (uint64_t base = 0; base < total; base += chunk.size()) {
        const size_t n = static_cast<size_t>(std::min<uint64_t>(chunk.size(), total - base));
        if (!SafeCopy(chunk.data(), reg.table + static_cast<uintptr_t>(base) * 4, n * 4)) { ++out.chunksLost; continue; }
        for (size_t i = 0; i < n; ++i) {
            const uint32_t node = chunk[i];
            if (reg.sbase && node >= reg.sbase && node < reg.sbase + static_cast<uintptr_t>(reg.scount) * 0x70) continue;      // already seen in the static pass
            Classify(node, out);
        }
    }
    auto uniq = [](std::vector<Ent>& v) {
        std::sort(v.begin(), v.end(), [](const Ent& a, const Ent& b) { return a.geom < b.geom; });
        v.erase(std::unique(v.begin(), v.end(), [](const Ent& a, const Ent& b) { return a.geom == b.geom; }), v.end());
    };
    uniq(out.actors);
    uniq(out.heroes);
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// transforms
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct Xf {
    float pos[3] = {0, 0, 0};
    float ax[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};   // WORLD images of the local unit vectors X, Y, Z (the three rows of the stored matrix, reversed)
    bool  ok = false;
};

// v' = v.x*P[6..8] + v.y*P[3..5] + v.z*P[0..2]   (FUN_005BD7A0 / FUN_005BD700, ZActor_vf034)
void Rot(const float* P, const float* v, float* o) {
    o[0] = v[0] * P[6] + v[1] * P[3] + v[2] * P[0];
    o[1] = v[0] * P[7] + v[1] * P[4] + v[2] * P[1];
    o[2] = v[0] * P[8] + v[1] * P[5] + v[2] * P[2];
}

// local matrix M (9 floats, reversed rows) -> images of local X, Y, Z
void MatToAxes(const float* M, float ax[3][3]) {
    for (int k = 0; k < 3; ++k) { ax[0][k] = M[6 + k]; ax[1][k] = M[3 + k]; ax[2][k] = M[0 + k]; }
}

// world transform of a ZGEOM node: local matrix + position, then up the parent chain (node+0x50), exactly like ZGEOM vf33 (0x5BD0E0)
bool NodeWorld(uintptr_t node, Xf* o) {
    __try {
        if (!IsUserPtr(node)) return false;
        float M[9], pos[3];
        memcpy(M, reinterpret_cast<const void*>(node), sizeof(M));
        memcpy(pos, reinterpret_cast<const void*>(node + 0x24), sizeof(pos));
        float ax[3][3];
        MatToAxes(M, ax);
        uintptr_t parent = *reinterpret_cast<const uintptr_t*>(node + 0x50);
        for (int depth = 0; parent && depth < 32; ++depth) {
            if (!IsUserPtr(parent)) return false;
            float P[9], pp[3];
            memcpy(P, reinterpret_cast<const void*>(parent), sizeof(P));
            memcpy(pp, reinterpret_cast<const void*>(parent + 0x24), sizeof(pp));
            float t[3];
            for (int a = 0; a < 3; ++a) { Rot(P, ax[a], t); memcpy(ax[a], t, sizeof(t)); }
            Rot(P, pos, t);
            pos[0] = t[0] + pp[0]; pos[1] = t[1] + pp[1]; pos[2] = t[2] + pp[2];
            parent = *reinterpret_cast<const uintptr_t*>(parent + 0x50);
        }
        for (int k = 0; k < 3; ++k) { if (!Finite(pos[k])) return false; o->pos[k] = pos[k]; }
        memcpy(o->ax, ax, sizeof(ax));
        o->ok = true;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ZActor body (ZActor+0x54B): pos[3] @+0, 3x3 @+0xC. false when there is none (the actor then lives in its node)
bool ActorBody(uintptr_t actor, Xf* o) {
    uint32_t body = 0;
    if (!Rd(actor + 0x54B, &body) || !IsUserPtr(body)) return false;
    float pos[3], M[9];
    if (!SafeCopy(pos, body, sizeof(pos)) || !SafeCopy(M, body + 0xC, sizeof(M))) return false;
    for (int k = 0; k < 3; ++k) if (!Finite(pos[k])) return false;
    for (int k = 0; k < 9; ++k) if (!Finite(M[k])) return false;
    memcpy(o->pos, pos, sizeof(pos));
    MatToAxes(M, o->ax);
    o->ok = true;
    return true;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// items in hands
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct ItemInfo {
    bool ok = false;
    char cls[40] = {};
    char name[56] = {};
    char tmpl[56] = {};
    bool isWeapon = false;
    bool hasAmmo = false;
    int32_t rounds = 0;         // ZItemAmmo +0x82 of the loaded ammo item
    uint32_t w96 = 0;           // ZItemWeapon +0x96 raw (guess: loaded flag / count)
};

bool StrStartsWith(const char* s, const char* p) { return strncmp(s, p, strlen(p)) == 0; }

// hand: 0x30C (left) / 0x374 (right) inside a ZLNKWHANDS-derived object (hero, ZActor, ZTRACKLNKHM2)
bool ReadHandItem(const Reg& reg, uintptr_t holder, uintptr_t handOff, ItemInfo* it) {
    uint8_t has = 0; uint32_t ref = 0;
    if (!Rd(holder + handOff + 0x55, &has) || has == 0) return false;
    if (!Rd(holder + handOff + 0x51, &ref)) return false;
    uint32_t vt = 0;
    const uintptr_t g = RefToGeom(reg, ref, &vt);
    if (!g) return false;
    const char* cn = ClassName(vt);
    if (!cn) return false;
    snprintf(it->cls, sizeof it->cls, "%s", cn);
    SafeCStrAt(g + 4, it->name, sizeof it->name);
    uint32_t tref = 0;
    if (Rd(g + 0x60, &tref)) {
        const uintptr_t tg = RefToGeom(reg, tref);
        if (tg) SafeCStrAt(tg + 4, it->tmpl, sizeof it->tmpl);
    }
    it->isWeapon = StrStartsWith(cn, "ZItemWeapon") || StrStartsWith(cn, "ZHM2ItemWeapon");
    if (it->isWeapon) {
        uint32_t aref = 0, avt = 0;
        if (Rd(g + 0x92, &aref)) {
            const uintptr_t ag = RefToGeom(reg, aref, &avt);
            if (ag && avt == kVtAmmo && Rd(ag + 0x82, &it->rounds)) it->hasAmmo = true;
        }
        Rd(g + 0x96, &it->w96);
    }
    it->ok = true;
    return true;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// engine state
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct EngineState {
    bool ok = false;
    bool paused = false, loading = false, sceneChange = false;
    int32_t depth = 0;
    char scene[96] = {};
};

EngineState GetEngineState(const Reg& reg) {
    EngineState s;
    if (!reg.edb) return s;
    uint8_t b = 0;
    if (Rd(reg.edb + 0xB9C, &b)) s.paused = b != 0;
    if (Rd(reg.edb + 0xBAA, &b)) s.loading = b != 0;
    if (Rd(reg.edb + 0xBA9, &b)) s.sceneChange = b != 0;
    Rd(reg.edb + 0x5D0F, &s.depth);
    SafeCStrAt(reg.edb + 0xBB7, s.scene, sizeof s.scene);
    s.ok = true;
    return s;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// JSON helpers
// ----------------------------------------------------------------------------------------------------------------------------------------------
void Appendf(std::string& s, const char* fmt, ...) {
    char buf[512];
    va_list ap; va_start(ap, fmt);
    const int n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n > 0) s.append(buf, static_cast<size_t>(n < static_cast<int>(sizeof buf) ? n : static_cast<int>(sizeof buf) - 1));
}
float Num(float f) { return Finite(f) ? f : 0.0f; }
float Nz(float f, float eps) { return (!Finite(f) || std::fabs(f) < eps) ? 0.0f : f; }       // no "-0" in the output
void AppendStr(std::string& s, const char* v) {
    s.push_back('"');
    for (; *v; ++v) {
        if (*v == '"' || *v == '\\') s.push_back('\\');
        s.push_back(*v);
    }
    s.push_back('"');
}
void AppendVec(std::string& s, const float* v, const char* fmt = "%.1f") {
    char b[64];
    const float eps = fmt[2] == '3' ? 0.0005f : fmt[2] == '2' ? 0.005f : 0.05f;      // fmt is "%.Nf"
    s.push_back('[');
    for (int i = 0; i < 3; ++i) { snprintf(b, sizeof b, fmt, Nz(v[i], eps)); if (i) s.push_back(','); s += b; }
    s.push_back(']');
}
// ,"raw":{"from":"0x530","hex":"..."}   -- bytes [from, to) of an object, hex, '??' when unreadable
void AppendRaw(std::string& s, uintptr_t obj, uint32_t from, uint32_t to) {
    static const char* H = "0123456789abcdef";
    std::vector<uint8_t> buf(to - from);
    const bool ok = SafeCopy(buf.data(), obj + from, buf.size());
    Appendf(s, ",\"raw\":{\"from\":\"0x%X\",\"hex\":\"", from);
    for (size_t i = 0; i < buf.size(); ++i) {
        if (ok) { s.push_back(H[buf[i] >> 4]); s.push_back(H[buf[i] & 15]); } else { s += "??"; }
    }
    s += "\"}";
}
void AppendItem(std::string& s, const ItemInfo& it) {
    s += "{\"cls\":"; AppendStr(s, it.cls);
    s += ",\"name\":"; AppendStr(s, it.name);
    s += ",\"tmpl\":"; AppendStr(s, it.tmpl);
    if (it.isWeapon) {
        if (it.hasAmmo) Appendf(s, ",\"ammo\":%d", it.rounds); else s += ",\"ammo\":null";
        Appendf(s, ",\"w96\":%u", it.w96);
    }
    s.push_back('}');
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// configuration
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct Config {
    bool enabled = false;
    DWORD periodMs = 200;
    int maxNpcs = 12;
    int rawNpcs = 0;
    int fwdAxis = 2;        // 0 = local X, 1 = Y, 2 = Z
    float fwdSign = -1.0f;      // forward = local -Z
    float rightSign = 1.0f;
};

Config LoadConfig() {
    Config c;
    const char* ini = ".\\h2re.ini";
    c.enabled  = GetPrivateProfileIntA("bot", "StateExport", 0, ini) != 0;
    c.periodMs = static_cast<DWORD>(std::max(50, std::min(5000, static_cast<int>(GetPrivateProfileIntA("bot", "StateMs", 200, ini)))));
    c.maxNpcs  = std::max(1, std::min(64, static_cast<int>(GetPrivateProfileIntA("bot", "StateNpcs", 12, ini))));
    c.rawNpcs  = std::max(0, std::min(64, static_cast<int>(GetPrivateProfileIntA("bot", "StateRaw", 0, ini))));
    char buf[16] = {};
    GetPrivateProfileStringA("bot", "StateForward", "-z", buf, sizeof buf, ini);
    const char* p = buf;
    c.fwdSign = 1.0f;
    if (*p == '-') { c.fwdSign = -1.0f; ++p; } else if (*p == '+') ++p;
    c.fwdAxis = (*p == 'x' || *p == 'X') ? 0 : (*p == 'y' || *p == 'Y') ? 1 : 2;
    c.rightSign = static_cast<int>(GetPrivateProfileIntA("bot", "StateRightSign", 1, ini)) < 0 ? -1.0f : 1.0f;   // UINT return: cast, or -1 never counts
    return c;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// one snapshot
// ----------------------------------------------------------------------------------------------------------------------------------------------
struct NpcOut {
    float dist = 0, distH = 0, dy = 0, bearing = 0;
    Xf    xf;
    const char* src = "";
    Ent   e;
    bool  alive = true;
    char  name[56] = {};
    ItemInfo item, itemL;
};

struct HeroMem {                    // previous hero sample for the velocity estimate
    uintptr_t geom = 0;
    float pos[3] = {};
    DWORD tick = 0;
    bool valid = false;
};

struct Totals { uint32_t seq = 0; uint32_t lastLog = 0; std::string lastKey; };

float NormDeg360(float d) { while (d < 0) d += 360.0f; while (d >= 360.0f) d -= 360.0f; return d; }
float NormDeg180(float d) { while (d <= -180.0f) d += 360.0f; while (d > 180.0f) d -= 360.0f; return d; }
const float kRad2Deg = 57.29577951308232f;

bool BuildState(const Config& cfg, HeroMem& mem, Totals& tot, std::string& json) {
    const Reg reg = GetReg();
    Scan scan;
    if (reg.ok) ScanRegistry(reg, scan);
    const EngineState es = GetEngineState(reg);

    // ---- pick the hero: the one AllocEntity recorded when several are alive (old + new level), else the last found
    Ent hero;
    {
        void* hint = h2::g_hero.load();
        for (const Ent& e : scan.heroes) {
            if (reinterpret_cast<void*>(e.geom) == hint) { hero = e; break; }
            hero = e;
        }
    }
    bool haveHero = false;
    float hp = 0, hpmax = 0;
    Xf hx;
    if (hero.geom) {
        float h = 0, m = 0;
        if (Rd(hero.geom + h2::kHeroHpOff, &h) && Rd(hero.geom + h2::kHeroMaxHpOff, &m) && Finite(h) && Finite(m) && m >= 1.0f && m <= 100000.0f &&
            NodeWorld(hero.node, &hx)) {
            hp = h; hpmax = m; haveHero = true;
        }
    }

    // ---- facing (horizontal forward vector) and velocity
    float fwd[3] = {0, 0, 1}, right[3] = {1, 0, 0};
    float yaw = 0;
    bool haveFwd = false;
    float vel[3] = {0, 0, 0}, velLocal[3] = {0, 0, 0}, speed = 0, velFR[2] = {0, 0};
    bool haveVel = false, haveVelLocal = false;
    const DWORD now = GetTickCount();
    if (haveHero) {
        const float* a = hx.ax[cfg.fwdAxis];
        float fx = a[0] * cfg.fwdSign, fz = a[2] * cfg.fwdSign;
        const float len = std::sqrt(fx * fx + fz * fz);
        if (len > 1e-4f) {
            fx /= len; fz /= len;
            fwd[0] = fx; fwd[1] = 0; fwd[2] = fz;
            right[0] = -fz; right[1] = 0; right[2] = fx;      // right-handed, Y up: right = forward x up (GUESS, see docs); forward -Z -> right +X
            yaw = NormDeg360(std::atan2(fx, -fz) * kRad2Deg); // compass style: 0 = facing world -Z, 90 = facing world +X
            haveFwd = true;
        }
        if (mem.valid && mem.geom == hero.geom && now - mem.tick >= 40 && now - mem.tick < 2000) {
            const float dt = (now - mem.tick) / 1000.0f;
            for (int k = 0; k < 3; ++k) vel[k] = (hx.pos[k] - mem.pos[k]) / dt;
            haveVel = true;
            const float sp = std::sqrt(vel[0] * vel[0] + vel[2] * vel[2]);
            speed = sp;
            if (haveFwd) {
                velFR[0] = vel[0] * fwd[0] + vel[2] * fwd[2];                          // cm/s along the facing direction (+ = forward)
                velFR[1] = (vel[0] * right[0] + vel[2] * right[2]) * cfg.rightSign;   // cm/s to the right
            }
            if (sp > 30.0f) {
                for (int ax = 0; ax < 3; ++ax) {
                    const float* A = hx.ax[ax];
                    velLocal[ax] = (vel[0] * A[0] + vel[2] * A[2]) / sp;            // horizontal velocity direction on each local axis
                }
                haveVelLocal = true;
            }
        }
        if (!mem.valid || mem.geom != hero.geom || now - mem.tick >= 40) {
            mem.geom = hero.geom; memcpy(mem.pos, hx.pos, sizeof mem.pos); mem.tick = now; mem.valid = true;
        }
    } else {
        mem.valid = false;
    }

    // ---- NPCs
    std::vector<NpcOut> npcs;
    int aliveCount = 0;
    for (const Ent& e : scan.actors) {
        NpcOut n;
        n.e = e;
        if (ActorBody(e.geom, &n.xf)) n.src = "body";
        else if (NodeWorld(e.node, &n.xf)) n.src = "node";
        else continue;
        uint32_t aliveFlag = 1;
        if (Rd(e.geom + 0x574, &aliveFlag)) n.alive = aliveFlag != 0;
        if (n.alive) ++aliveCount;
        if (haveHero) {
            const float dx = n.xf.pos[0] - hx.pos[0], dy = n.xf.pos[1] - hx.pos[1], dz = n.xf.pos[2] - hx.pos[2];
            n.dy = dy;
            n.distH = std::sqrt(dx * dx + dz * dz);
            n.dist = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (haveFwd) n.bearing = NormDeg180(std::atan2(dx * right[0] + dz * right[2], dx * fwd[0] + dz * fwd[2]) * kRad2Deg * cfg.rightSign);
        }
        npcs.push_back(n);
    }
    if (haveHero) std::sort(npcs.begin(), npcs.end(), [](const NpcOut& a, const NpcOut& b) { return a.dist < b.dist; });
    if (static_cast<int>(npcs.size()) > cfg.maxNpcs) npcs.resize(static_cast<size_t>(cfg.maxNpcs));
    for (NpcOut& n : npcs) {
        SafeCStrAt(n.e.geom + 4, n.name, sizeof n.name);
        if (reg.ok) {
            ReadHandItem(reg, n.e.geom, 0x374, &n.item);
            ReadHandItem(reg, n.e.geom, 0x30C, &n.itemL);
        }
    }

    // ---- mode
    const char* mode = "?";
    if (!es.ok)                                  mode = "?";
    else if (es.loading || es.sceneChange)       mode = "loading";
    else if (haveHero)                           mode = es.paused ? "paused" : "level";
    else                                         mode = "menu";

    // ---- JSON
    json.clear();
    json.reserve(8192);
    Appendf(json, "{\"t\":%u,\"seq\":%u,\"mode\":", now, ++tot.seq);
    AppendStr(json, mode);
    json += ",\"level\":"; AppendStr(json, es.scene);
    Appendf(json, ",\"paused\":%s,\"loading\":%s,\"depth\":%d", es.paused ? "true" : "false", (es.loading || es.sceneChange) ? "true" : "false", es.depth);
    Appendf(json, ",\"units\":\"cm\",\"registry\":{\"ok\":%s,\"static\":%u,\"geoms\":%d,\"actors\":%d,\"heroes\":%d,\"lost\":%d}",
            reg.ok ? "true" : "false", reg.scount, scan.geoms, static_cast<int>(scan.actors.size()), static_cast<int>(scan.heroes.size()), scan.chunksLost);

    json += ",\"hero\":";
    if (!haveHero) {
        json += "null";
    } else {
        json += "{\"pos\":"; AppendVec(json, hx.pos);
        if (haveFwd) { Appendf(json, ",\"yaw\":%.1f,\"fwd\":", Nz(yaw, 0.05f)); AppendVec(json, fwd, "%.3f"); }
        json += ",\"axes\":{\"x\":"; AppendVec(json, hx.ax[0], "%.3f");
        json += ",\"y\":"; AppendVec(json, hx.ax[1], "%.3f");
        json += ",\"z\":"; AppendVec(json, hx.ax[2], "%.3f"); json += "}";
        Appendf(json, ",\"hp\":%.1f,\"hpmax\":%.1f,\"dead\":%s", Nz(hp, 0.05f), Num(hpmax), hp <= 0.0f ? "true" : "false");
        if (haveVel) { json += ",\"vel\":"; AppendVec(json, vel); Appendf(json, ",\"speed\":%.0f,\"vel_fwd\":%.0f,\"vel_right\":%.0f", Nz(speed, 0.5f), Nz(velFR[0], 0.5f), Nz(velFR[1], 0.5f)); }
        if (haveVelLocal) { json += ",\"vel_local\":"; AppendVec(json, velLocal, "%.2f"); }
        ItemInfo r, l;
        const bool hasR = reg.ok && ReadHandItem(reg, hero.geom, 0x374, &r);
        const bool hasL = reg.ok && ReadHandItem(reg, hero.geom, 0x30C, &l);
        const ItemInfo* main = hasR ? &r : (hasL ? &l : nullptr);
        json += ",\"item\":";
        if (main) AppendStr(json, main->tmpl[0] ? main->tmpl : main->name); else json += "null";
        json += ",\"item_right\":"; if (hasR) AppendItem(json, r); else json += "null";
        json += ",\"item_left\":";  if (hasL) AppendItem(json, l); else json += "null";
        if (cfg.rawNpcs > 0) AppendRaw(json, hero.geom, 0xB61, 0x1263);
        Appendf(json, ",\"ptr\":\"0x%08X\"}", static_cast<unsigned>(hero.geom));
    }

    Appendf(json, ",\"npcs_total\":%d,\"npcs_alive\":%d,\"npcs\":[", static_cast<int>(scan.actors.size()), aliveCount);
    for (size_t i = 0; i < npcs.size(); ++i) {
        const NpcOut& n = npcs[i];
        if (i) json.push_back(',');
        json += "{\"cls\":"; AppendStr(json, ClassName(n.e.vt) ? ClassName(n.e.vt) : "?");
        json += ",\"name\":"; AppendStr(json, n.name);
        json += ",\"pos\":"; AppendVec(json, n.xf.pos);
        if (haveHero) Appendf(json, ",\"dist\":%.0f,\"dist_h\":%.0f,\"dy\":%.0f,\"bearing\":%.0f", Nz(n.dist, 0.5f), Nz(n.distH, 0.5f), Nz(n.dy, 0.5f), Nz(n.bearing, 0.5f));
        // heading of the NPC itself (same forward-axis choice as the hero)
        {
            const float* a = n.xf.ax[cfg.fwdAxis];
            const float fx = a[0] * cfg.fwdSign, fz = a[2] * cfg.fwdSign;
            if (std::sqrt(fx * fx + fz * fz) > 1e-4f) Appendf(json, ",\"yaw\":%.0f", Nz(NormDeg360(std::atan2(fx, -fz) * kRad2Deg), 0.5f));
        }
        Appendf(json, ",\"alive\":%s,\"alert\":null,\"hp\":null,\"src\":\"%s\"", n.alive ? "true" : "false", n.src);
        json += ",\"item\":";
        if (n.item.ok) AppendStr(json, n.item.tmpl[0] ? n.item.tmpl : n.item.name);
        else if (n.itemL.ok) AppendStr(json, n.itemL.tmpl[0] ? n.itemL.tmpl : n.itemL.name);
        else json += "null";
        if (static_cast<int>(i) < cfg.rawNpcs) AppendRaw(json, n.e.geom, 0x530, 0x7B5);
        Appendf(json, ",\"ptr\":\"0x%08X\"}", static_cast<unsigned>(n.e.geom));
    }
    json += "]}\n";

    // ---- diagnostics in h2re.log: on change (scene / hero / counts) at most every 2 s, the first ones always
    {
        char key[160];
        snprintf(key, sizeof key, "%s|%08X|%d|%d|%d", es.scene, static_cast<unsigned>(hero.geom), static_cast<int>(scan.actors.size()), aliveCount, haveHero ? 1 : 0);
        if (tot.lastKey != key && (tot.seq <= 5 || now - tot.lastLog > 2000)) {
            tot.lastKey = key; tot.lastLog = now;
            std::string hist;
            int shown = 0;
            std::vector<std::pair<int, std::string>> byCount;
            for (const auto& kv : scan.histogram) byCount.push_back({kv.second, kv.first});
            std::sort(byCount.begin(), byCount.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (const auto& kv : byCount) { if (shown++ >= 14) break; char b[80]; snprintf(b, sizeof b, " %s=%d", kv.second.c_str(), kv.first); hist += b; }
            h2::Log("StateExport: mode=%s scene='%s' depth=%d paused=%d loading=%d reg=%d table=%08X mask=%X static=%08X/%u geoms=%d hero=%08X(%s) hp=%.1f/%.1f pos=(%.0f,%.0f,%.0f) npcs=%d alive=%d |%s",
                    mode, es.scene, es.depth, es.paused, es.loading, reg.ok, static_cast<unsigned>(reg.table), reg.mask, static_cast<unsigned>(reg.sbase), reg.scount, scan.geoms,
                    static_cast<unsigned>(hero.geom), haveHero ? "ok" : "none", hp, hpmax, hx.pos[0], hx.pos[1], hx.pos[2],
                    static_cast<int>(scan.actors.size()), aliveCount, hist.c_str());
        }
    }
    return true;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------
// file output + worker
// ----------------------------------------------------------------------------------------------------------------------------------------------
std::string ExeDir() {
    char p[MAX_PATH] = {};
    DWORD n = GetModuleFileNameA(nullptr, p, MAX_PATH);
    std::string s(p, n);
    const size_t k = s.find_last_of("\\/");
    return k == std::string::npos ? std::string(".") : s.substr(0, k);
}

bool WriteAtomic(const std::string& dir, const std::string& json) {
    const std::string tmp = dir + "\\h2re_state.json.tmp", fin = dir + "\\h2re_state.json";
    HANDLE f = CreateFileA(tmp.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD wr = 0;
    const BOOL ok = WriteFile(f, json.data(), static_cast<DWORD>(json.size()), &wr, nullptr);
    CloseHandle(f);
    if (!ok || wr != json.size()) return false;
    for (int attempt = 0; attempt < 4; ++attempt) {              // a reader that holds the old file open without FILE_SHARE_DELETE makes the replace fail: retry briefly
        if (MoveFileExA(tmp.c_str(), fin.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
        Sleep(3);
    }
    return false;
}

bool BuildGuarded(const Config& cfg, HeroMem& mem, Totals& tot, std::string& json) {
    __try { return BuildState(cfg, mem, tot, json); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

DWORD WINAPI Worker(LPVOID) {
    h2::IniWatch watch;
    Config cfg;
    HeroMem mem;
    Totals tot;
    std::string json;
    const std::string dir = ExeDir();
    uint32_t okCount = 0, failBuild = 0, failWrite = 0;
    DWORD lastFailLog = 0;
    bool wasEnabled = false;
    h2::DiagIgnoreCurrentThread();   // our __try/__except probes fault on purpose; keep them out of the diag log and its 60-line budget
    for (;;) {
        if (watch.Changed()) {
            const Config n = LoadConfig();
            if (n.enabled != cfg.enabled || n.periodMs != cfg.periodMs || n.maxNpcs != cfg.maxNpcs || n.rawNpcs != cfg.rawNpcs || n.fwdAxis != cfg.fwdAxis || n.fwdSign != cfg.fwdSign ||
                n.rightSign != cfg.rightSign)
                h2::Log("StateExport: enabled=%d StateMs=%lu StateNpcs=%d StateRaw=%d forward=%s%c rightSign=%g dir=%s", n.enabled ? 1 : 0, n.periodMs, n.maxNpcs, n.rawNpcs,
                        n.fwdSign < 0 ? "-" : "", "xyz"[n.fwdAxis], n.rightSign, dir.c_str());
            cfg = n;
        }
        if (!cfg.enabled) { wasEnabled = false; Sleep(250); continue; }
        if (!wasEnabled) { wasEnabled = true; mem.valid = false; }
        try {
            if (BuildGuarded(cfg, mem, tot, json)) {
                if (WriteAtomic(dir, json)) {
                    if (okCount++ == 0) h2::Log("StateExport: first file written (%zu bytes) to %s\\h2re_state.json", json.size(), dir.c_str());
                } else ++failWrite;
            } else ++failBuild;
        } catch (...) { ++failBuild; }
        const DWORD now = GetTickCount();
        if ((failBuild || failWrite) && now - lastFailLog > 10000) {
            lastFailLog = now;
            h2::Log("StateExport: %u snapshots ok, build failures %u, write failures %u (GetLastError %lu)", okCount, failBuild, failWrite, GetLastError());
        }
        Sleep(cfg.periodMs);
    }
    return 0;
}

void Start() { CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr); }

struct Registrar { Registrar() { h2::AtStartup(&Start); } } g_registrar;

} // namespace
