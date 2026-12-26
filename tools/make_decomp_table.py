#!/usr/bin/env python3
"""Generate hook/decomp_table.gen.cpp: the table behind the [decomp] switch in h2re.ini (hook/decomp.cpp).

One row per lab-verified function in data/workqueue.json (status done, lab verdict PASS). A row carries
  * the address, the name (= the reimplementation's symbol in h2::impl) and its groups (area, class, tier, x87, played),
  * the first bytes of the original and a hash of its whole body, both read from the PRISTINE exe (game/hitman2.exe),
    so the DLL refuses to hook a patched exe or another build (no game code is stored beyond 16 bytes per function),
  * a pointer to the reimplementation. The extern declaration is copied from the .cpp, so the signature is exact.
  * flag 8 (entryEax) when the reimplementation's second parameter is named `entryEax`: the original may return the caller's EAX, the stub passes it in EDX.
  * flag 16 (cdecl) when the reimplementation is declared `__cdecl` (a free function whose caller pops: the original ends in a plain RET and every argument is on
    the stack). The stub copies the arguments, calls it, drops the copies and returns with RET. No entryEax for these (EDX is not a parameter).
Sanity checks done here (the build fails loudly instead of the game): every impl exists once and is __fastcall with external linkage,
the stack bytes its signature pops equal the original's RET n, and the body hash matches the address range of the original.

  python -I tools/make_decomp_table.py                          # regenerate the table
  python -I tools/make_decomp_table.py --trace-list [PATH] [--only-unplayed]   # also write an h2trace.txt for the runtime tracer
  python -I tools/make_decomp_table.py --played h2trace_summary.txt [more summaries]
        # add the functions that ran in a real session to data/decomp_played.json (= the 'played' group; sessions accumulate), then regenerate
"""
import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / "data" / "workqueue.json"
EXE = ROOT / "game" / "hitman2.exe"
PLAYED = ROOT / "data" / "decomp_played.json"
AUDIT = ROOT / "data" / "return_audit.json"          # tools/audit_eax.py --write
OUT = ROOT / "hook" / "decomp_table.gen.cpp"
DEFAULT_TRACE_LIST = "h2trace.txt"
PREFIX = 16


def load_pe(path):
    data = path.read_bytes()
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    nsec = struct.unpack_from("<H", data, pe + 6)[0]
    optsz = struct.unpack_from("<H", data, pe + 20)[0]
    base = struct.unpack_from("<I", data, pe + 24 + 28)[0]
    secs = []
    for i in range(nsec):
        o = pe + 24 + optsz + 40 * i
        vsize, va, rsize, raw = struct.unpack_from("<IIII", data, o + 8)
        secs.append((base + va, max(vsize, rsize), raw, rsize))
    return data, secs


def read_va(data, secs, va, n):
    for sva, ssize, raw, rsize in secs:
        if sva <= va and va + n <= sva + min(ssize, rsize):
            return data[raw + (va - sva): raw + (va - sva) + n]
    raise ValueError(f"{va:08X}+{n} not inside a raw section")


def fnv1a(b):
    h = 0x811C9DC5
    for c in b:
        h = ((h ^ c) * 0x01000193) & 0xFFFFFFFF
    return h


CONV = {}          # stem -> "fastcall" | "cdecl", filled by signature()


def signature(file_stem):
    """(return type, [param declarations]) of h2::impl::<stem> from its source file; the calling convention goes to CONV[stem]."""
    hits = list((ROOT / "src").rglob(file_stem + ".cpp"))
    if len(hits) != 1:
        raise ValueError(f"{file_stem}: {len(hits)} source files")
    text = hits[0].read_text()
    m = re.search(r"^(?!\s*//)([^\n]*?)\b__(fastcall|cdecl)\s+" + re.escape(file_stem) + r"\s*\(", text, re.M)       # a signature in a // comment line does not count
    if not m:
        raise ValueError(f"{file_stem}: no __fastcall (or __cdecl) definition")
    CONV[file_stem] = m.group(2)
    ret = re.sub(r"__declspec\(\s*naked\s*\)", "", m.group(1)).strip()          # `naked` is a definition attribute, not allowed on the extern declaration
    if re.search(r"\b(static|inline)\b", ret) or "namespace" in ret:
        raise ValueError(f"{file_stem}: needs external linkage (found '{ret}')")
    if "namespace h2::impl" not in text[: m.start()]:
        raise ValueError(f"{file_stem}: not defined in namespace h2::impl")
    i, depth = m.end(), 1
    j = i
    while depth:
        depth += (text[j] == "(") - (text[j] == ")")
        j += 1
    if "naked" in m.group(1):
        b = text.find("{", j)
        NAKED_EDX[file_stem] = edx_first_use(text[b + 1: text.find("\n}", b)])
        p2 = (text[i:j - 1].split(",") + ["", ""])[1]                           # the second parameter as written: `void* /*edx*/` is a placeholder,
        note = " ".join(re.findall(r"/\*(.*?)\*/", p2)).strip().lower()        # `const void* /*angles*/` or `float* src` names a real EDX input
        named = len(re.sub(r"/\*.*?\*/", "", p2).split()) >= 2                 # (a true register convention: ECX and EDX both carry arguments)
        NAKED_P2_PLACEHOLDER[file_stem] = note in ("edx", "unused") or (not note and not named)
    raw = re.sub(r"/\*\s*entryEax\s*\*/", " entryEax ", text[i:j - 1])        # a naked function names its parameters in comments: `uint32_t /*entryEax*/` IS the entryEax
    params = re.sub(r"/\*.*?\*/", "", raw).strip()                         #   parameter (2026-11-19: 40 such functions got no flag 8, the stub left EDX alone and `mov eax,edx` returned garbage)
    return ret, [p.strip() for p in params.split(",") if p.strip()]


NAKED_EDX = {}          # stem -> "read" / "write" / None for the naked reimplementations
NAKED_P2_PLACEHOLDER = {}   # stem -> True when a naked function's second parameter is only the EDX placeholder, not a named input
_EDX = re.compile(r"\b(edx|dx|dl|dh)\b", re.I)


def edx_first_use(body):
    """What the first instruction of a naked body that names EDX does with it: 'read', 'write' or None (linear scan; `push edx` is a save and is skipped; a
    `call` ends the scan, EDX is dead after it). A naked reimplementation that READS EDX first takes the caller's EAX from it (`mov eax,edx`): the hook stub
    fills EDX only for rows with the entryEax flag, so such a function must name its second parameter entryEax (the mission-load crash class of 2026-11-19)."""
    for line in body.splitlines():
        t = re.sub(r"//.*|;.*", "", line).strip()
        t = re.sub(r"^__asm\b\s*\{?", "", t).strip().rstrip("}").strip()
        t = re.sub(r"^\w+:\s*", "", t)
        if not t:
            continue
        if re.match(r"call\b", t, re.I):
            return None
        if re.match(r"cdq\b", t, re.I):                         # `cdq` writes EDX (the sign of EAX) without naming it (FUN_00552370, wave sz)
            return "write"
        if re.match(r"rdtsc\b", t, re.I):                       # `rdtsc` writes EDX:EAX without naming them (FUN_00419a30, wave vc, int_r1225)
            return "write"
        if not _EDX.search(t):
            continue
        mm = re.match(r"(\w+)\s+([^,]+)(?:,\s*(.*))?$", t)
        if not mm:
            return "read"
        op, dst, src = mm.group(1).lower(), mm.group(2).strip().lower(), (mm.group(3) or "").strip().lower()
        if op == "push" and dst == "edx":
            continue
        if dst in ("edx", "dx", "dl") and (op == "pop" or op == "cdq" or (op in ("mov", "lea", "movzx", "movsx") and not _EDX.search(src))
                                           or (op in ("xor", "sub") and src == dst)):
            return "write"
        return "read"
    return None


def stack_bytes(params, first=2):
    """Bytes of the stack arguments; first = 2 skips (self, edx) of a __fastcall reimplementation, 0 for __cdecl."""
    total = 0
    for p in params[first:]:
        ty = p.rsplit(None, 1)[0] if " " in p else p
        # int_r1222: a pointer / reference is 4 bytes whatever it points at (`double* out` of 005C0E40 was counted as 8)
        total += 8 if re.search(r"double|int64|long long", ty) and not re.search(r"[*&]", p) else 4
    return total


def class_of(stem):
    return stem.split("_")[0]


_SITES = None


def tail_pop_ok(address, popped):
    """A function that ends in `jmp callee` (tier 6) pops whatever the CALLEE's RET n pops: accept the signature when a tail-jump target of the
    function is known to pop exactly that many bytes, or when no target's RET is known (a jmp-thunk chain / a virtual dispatch)."""
    global _SITES
    if _SITES is None:
        sp = ROOT / "data" / "lab_sites.json"
        _SITES = json.loads(sp.read_text()) if sp.exists() else {}
    tails = [x for x in _SITES.get(address, []) if x.get("kind") == "tailjmp"]
    if not tails:
        return False
    known = []
    for x in tails:
        c = x.get("callee", {})
        if c.get("known") and c.get("ret_imm"):
            known.extend(c["ret_imm"])
    return (not known) or popped in known



# Naked VERBATIM reimplementations that compare against the address of their own stack frame (a compiler self-assignment guard: `lea ecx,[esp] ; cmp eax,ecx`) and themselves
# preserve exactly the registers the original preserves: they need the plain jmp stub (ESP at entry = the caller's), not the wrapping stub that pres != 0 would give them.
NAKED_EXACT_FRAME = {"FUN_004ea020"}

PARTIAL_REGS = False   # --partial-regs: a write to CX/CL/CH (DX/DL/DH) counts as a write to ECX (EDX)


def regs_preserved(body, addr):
    """Bit 0 / bit 1 = the ORIGINAL never writes ECX / EDX (and has no call or jump out, so nothing it calls can either). Such a function leaves both registers
    exactly as the caller had them, and the game's own compiler may rely on that (it knows the callee: same translation unit). A compiled reimplementation, and
    the entryEax stub, clobber them: the hook stub then saves and restores the registers the original preserved."""
    try:
        import capstone
    except ImportError:
        return 0
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    end = addr + len(body)
    written = set()
    for i in md.disasm(body, addr):
        if i.mnemonic == "call":
            return 0
        if i.mnemonic == "jmp":
            ops = i.operands
            if not ops or ops[0].type != capstone.x86.X86_OP_IMM or not (addr <= ops[0].imm < end):
                return 0
        _, w = i.regs_access()
        written |= set(w)
    if PARTIAL_REGS:
        x = capstone.x86
        if written & {x.X86_REG_CX, x.X86_REG_CL, x.X86_REG_CH}:
            written.add(x.X86_REG_ECX)
        if written & {x.X86_REG_DX, x.X86_REG_DL, x.X86_REG_DH}:
            written.add(x.X86_REG_EDX)
    r = 0
    if capstone.x86.X86_REG_ECX not in written:
        r |= 1
    if capstone.x86.X86_REG_EDX not in written:
        r |= 2
    return r



def computed_tail_only(body, addr):
    """The original has no RET at all and ends in a COMPUTED jump (`jmp [eax+disp]`: a virtual-dispatch thunk): it pops whatever the slot target's RET n
    pops, which depends on the receiver classes; the arity was derived from every vtable holding the thunk."""
    try:
        import capstone
    except ImportError:
        return False
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    jm = False
    for i in md.disasm(body, addr):
        if i.mnemonic in ("ret", "retn"):
            return False
        if i.mnemonic == "jmp" and (not i.operands or i.operands[0].type != capstone.x86.X86_OP_IMM):
            jm = True
    return jm



def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--trace-list", nargs="?", const=DEFAULT_TRACE_LIST, default=None)
    ap.add_argument("--played", nargs="*", default=None)
    ap.add_argument("--only-unplayed", action="store_true", help="with --trace-list: trace only the functions no session has seen running yet")
    ap.add_argument("--partial-regs", action="store_true", help="pres bits: count a write to CX/CL/CH or DX/DL/DH as a write to ECX / EDX "
                    "(the original then does not preserve the full register; opt-in until the hooked rows it changes are confirmed live)")
    a = ap.parse_args()
    global PARTIAL_REGS
    PARTIAL_REGS = a.partial_regs

    if a.played:
        counts, pcs = {}, {}
        if PLAYED.exists():                                    # sessions accumulate
            old = json.loads(PLAYED.read_text())
            counts.update(old.get("calls", {}))
            pcs.update(old.get("pc", {}))
        for f in a.played:
            for line in Path(f).read_text().splitlines():
                m = re.match(r"^([0-9A-Fa-f]{8})\s+\S+\s+(\d+)(?:\s+pc=(.*))?\s*$", line)
                if m and int(m.group(2)) > 0:
                    k = m.group(1).upper()
                    counts[k] = counts.get(k, 0) + int(m.group(2))
                    if m.group(3):
                        pcs[k] = sorted(set(pcs.get(k, [])) | set(m.group(3).split()), key=int)
        PLAYED.write_text(json.dumps({"about": "Calls seen per address in real sessions (tools/make_decomp_table.py --played); "
                                      "pc = x87 precision bits (24/53/64) in effect at the calls; the 'played' group of [decomp].",
                                      "calls": dict(sorted(counts.items())), "pc": dict(sorted(pcs.items()))}, indent=1) + "\n", newline="\n")
        print(f"{len(counts)} functions with at least one call recorded in {PLAYED.name}")
    played = json.loads(PLAYED.read_text())["calls"] if PLAYED.exists() else {}
    audit = json.loads(AUDIT.read_text()) if AUDIT.exists() else {}

    q = json.loads(QUEUE.read_text())["queue"]
    rows = [e for e in q if e["status"] == "done" and e.get("lab", {}).get("verdict") == "PASS"]
    nohook = [e for e in rows if e.get("hook") is False]      # lab-verified, but the hook stub cannot carry it (e.g. a __cdecl free function)
    if nohook:
        print("not hookable (queue 'hook': false): " + ", ".join(f"{e['file']} ({e.get('hook_reason', '?')})" for e in nohook))
    rows = [e for e in rows if e.get("hook") is not False]
    data, secs = load_pe(EXE)

    entries, problems, cdecl_rows = [], [], {}
    seen_names, seen_addrs = set(), set()
    for e in sorted(rows, key=lambda r: int(r["address"], 16)):
        stem, addr = e["file"], int(e["address"], 16)
        try:
            ret, params = signature(stem)
            if CONV[stem] == "cdecl":
                params = [p for p in params if p != "void"]
                nb = stack_bytes(params, 0)
                if e["ret_imm"] != 0:
                    raise ValueError(f"__cdecl reimplementation, but the original ends in RET {e['ret_imm']}")
                if nb > 48:
                    raise ValueError(f"__cdecl with {nb} argument bytes: the stub has room for 48")
                if any("entryEax" in p for p in params):
                    raise ValueError("entryEax is not available to a __cdecl reimplementation")
                body = read_va(data, secs, addr, e["size"])
                cdecl_rows[stem] = nb
            elif len(params) < 2:
                raise ValueError("needs (self, edx, ...)")
            elif NAKED_EDX.get(stem) == "read" and "entryEax" not in params[1] and NAKED_P2_PLACEHOLDER.get(stem, True):
                raise ValueError("naked body reads EDX before writing it, but the second parameter is not named entryEax (the stub would not fill EDX)")
            elif stack_bytes(params) != e["ret_imm"] and not tail_pop_ok(e["address"], stack_bytes(params)) and not computed_tail_only(read_va(data, secs, addr, e["size"]), addr):
                raise ValueError(f"signature pops {stack_bytes(params)} bytes, the original RET {e['ret_imm']}")
            body = read_va(data, secs, addr, e["size"])
        except ValueError as ex:
            problems.append(f"{stem} {e['address']}: {ex}")
            continue
        if stem in seen_names or addr in seen_addrs:
            problems.append(f"{stem} {e['address']}: duplicate name or address")
            continue
        seen_names.add(stem); seen_addrs.add(addr)
        groups = {"area": e["area"], "cls": class_of(stem), "tier": e["tier"], "x87": bool(e["x87"])}
        groups["pres"] = 0 if stem in NAKED_EXACT_FRAME else regs_preserved(body, addr)
        if groups["pres"] and stem not in cdecl_rows and stack_bytes(params) > 60:
            # the wrapping stub (hook/decomp.cpp MakeStub, pres != 0) copies every argument with `push dword [esp+imm8]`: 51 + 4 per dword must fit kStubSize (112)
            problems.append(f"{stem} {e['address']}: the original preserves ECX/EDX (pres={groups['pres']}) and pops {stack_bytes(params)} bytes: too many for the wrapping hook stub")
            continue
        entries.append((addr, e["size"], fnv1a(body), stem, groups, ret, params, body[:PREFIX], played.get(f"{addr:08X}", 0) > 0))
    if problems:
        print("\n".join(problems))
        print(f"{len(problems)} problem(s): table NOT written")
        return 1

    L = ["// GENERATED by tools/make_decomp_table.py from data/workqueue.json - do not edit. One row per lab-verified function.",
         "// Bytes: only the first 16 of each original (to check the hook target) plus an FNV-1a hash of the whole body.",
         '#include "h2/decomp.h"', "", "namespace h2::impl {"]
    for addr, size, h, stem, g, ret, params, pre, pl in entries:
        L.append(f"{ret} __{CONV[stem]} {stem}({', '.join(params)});")
    L += ["}", "", "namespace h2 {", "", "namespace {", "const DecompEntry kTable[] = {"]
    for addr, size, h, stem, g, ret, params, pre, pl in entries:
        cd = stem in cdecl_rows
        flags = (1 if g["x87"] else 0) | (2 if pl else 0) | (4 if audit.get(stem, {}).get("risk") else 0) | (8 if not cd and "entryEax" in params[1] else 0) | (16 if cd else 0)
        prefix = ", ".join(f"0x{b:02X}" for b in pre)
        L.append(f'    {{0x{addr:08X}, {size}, 0x{h:08X}u, "{stem}", "{g["area"]}", "{g["cls"]}", {g["tier"]}, {flags}, {g["pres"]}, {cdecl_rows[stem] if cd else stack_bytes(params)}, '
                 f'reinterpret_cast<void*>(&impl::{stem}), {len(pre)}, {{{prefix}}}}},')
    L += ["};", "} // namespace", "", "const DecompEntry* DecompTable(size_t* count) {",
          "    *count = sizeof(kTable) / sizeof(kTable[0]);", "    return kTable;", "}", "", "} // namespace h2", ""]
    OUT.write_text("\n".join(L), encoding="ascii", newline="\n")
    nx = sum(1 for e in entries if e[4]["x87"])
    npl = sum(1 for e in entries if e[8])
    print(f"{len(entries)} functions -> {OUT.relative_to(ROOT)}  ({nx} x87, {npl} played)")

    if a.trace_list:
        out = Path(a.trace_list)
        out.parent.mkdir(parents=True, exist_ok=True)
        # The tracer runs the ORIGINAL behind a 5-byte jump patch at its first bytes. A function that branches back to its own bytes 1..4 (a loop head right
        # after a 2-byte test: FUN_00440270 `test ecx,ecx; jz; L: ...; jnz L` with L at +4) then jumps into the middle of that patch and executes garbage:
        # seen as crashes while loading a mission. Such a function is never traced.
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True

        def branches_into_patch(addr, size):
            for i in md.disasm(read_va(data, secs, addr, size), addr):
                if (i.mnemonic.startswith("j") or i.mnemonic.startswith("loop")) and i.operands and i.operands[0].type == capstone.x86.X86_OP_IMM                         and addr < i.operands[0].imm < addr + 5:
                    return True
            return False

        skipped = [stem for addr, size, h, stem, g, ret, params, pre, pl in entries if not (a.only_unplayed and pl) and branches_into_patch(addr, size)]
        lines = [f"{addr:08X} {stem} {pre.hex().upper()}" for addr, size, h, stem, g, ret, params, pre, pl in entries
                 if not (a.only_unplayed and pl) and stem not in skipped]
        if skipped:
            print(f"not traced (a branch into the first 5 bytes, the tracer's patch): {len(skipped)}: " + ", ".join(skipped))
        out.write_text("# <addr> <name> <expected first bytes>  (generated by tools/make_decomp_table.py --trace-list)\n"
                       + "\n".join(lines) + "\n", encoding="ascii")
        print(f"{len(lines)} trace lines -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
