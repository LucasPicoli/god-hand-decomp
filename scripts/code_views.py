#!/usr/bin/env python3
"""Build browsable views of the boot ELF's code: call graph, heights, sizes, what's left.

    python3 scripts/code_views.py [--notes FILE] [--out DIR]
    python3 scripts/code_views.py --save-data progress/code_views.json
    python3 scripts/code_views.py --from-data progress/code_views.json --out DIR

Writes self-contained HTML pages to build/code_views/ (open index.html) and
prints the figures the pages quote. Standard library only. Run it after
scripts/resplat.sh, because the calls and the function tables come from asm/.

Reads:
  - asm/cod/000000.s and asm/data/cod/*.s: functions, sizes, calls, tables;
  - progress/report.json: which functions match;
  - compile_config.json: the C unit of each carved function;
  - config/symbol_addrs.txt: the current name of each function;
  - progress/function_categories.json and progress/unit_subsystems.json: the
    subsystem, where it is recorded;
  - include/godhand/*.h: the header that declares each function.

The pages hold names, addresses, sizes and graph structure. The retail bytes in
asm/'s comments are never read into the data, and no string from the ELF is
written out.

--notes takes a JSON file of your own working notes, keyed by function name.
Every field is optional:

    {"func_00123456": {"count_diff": "3 words differ (of 106)",
                       "blocker": "needs a header", "note": "free text"}}

"count_diff" is what scripts/count_diff.py printed for your draft, without the
name. Two more pages then appear: bytes by blocker, and size against distance.

--save-data writes the pages' data to a JSON file and renders nothing.
scripts/progress.sh keeps progress/code_views.json current this way, and CI
renders the public pages with --from-data, because CI has no asm/.
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HTML = Path(__file__).resolve().parent / "code_views_html"

MATCHED, IN_C_UNIT, ASM_ONLY, DRAFT = range(4)

# Subsystem groups: key, label, and the subsystems of unit_subsystems.json (or the
# categories of function_categories.json) that each one covers.
GROUPS = [
    ("enemy", "Enemies and battle", {"enemy", "battle"}),
    ("player", "Player", {"player"}),
    ("object", "Objects and physics", {"object", "physics"}),
    ("gfx", "Effects and camera", {"gfx", "camera"}),
    ("menu", "Menus", {"id", "ui"}),
    ("sound", "Sound", {"sound"}),
    ("system", "System, events, casino", {"system", "event", "casino"}),
    ("cri", "CRI middleware", {"cri-middleware"}),
    ("sdk", "SDK and C runtime", {"sce-runtime", "crt"}),
    ("unknown", "Not known", set()),
]
GROUP_KEYS = [key for key, _, _ in GROUPS]
FAMILY_TO_GROUP = {family: key for key, _, families in GROUPS for family in families}

# Class and function name prefixes whose subsystem is plain from the name.
PREFIXES = [
    ("menu", r"cID|ID[A-Z]|cSub[A-Z]|cCock|cMess|cFont|Menu|cShop|cTitle|cOption"),
    ("gfx", r"cCam|cPlCam|Camera|[cC]?Esp|esp|Eff|cFilter|classCFILTER|classFADE|cWorldLight"),
    ("enemy", r"cEm|Em_|em\d\d"),
    ("player", r"cPl|pl\d\d|Player"),
    ("object", r"cOm|cOl|cObj|cItem|cColl|cDoor"),
    ("sound", r"cSnd|Snd|cBgm|cSe_|Sde"),
    ("system", r"cRoom|cArea|cMovie|cEvent|cScenario|cCasino|Coliseum|Poker|DogRace|cCoreSave"),
    ("cri", r"ADX|adx|mwPly|mwsf|sfxcnv|mpvlib|aixp|dvCi|htCi|SFD|SFX_|SFTST|LSC_|CFT_|SJ[A-Z]+_"),
    ("sdk", r"sce[A-Z]|_"),
]

SMALL_BYTES = 1024      # "small and widely called": under this many bytes...
WIDE_CALLERS = 10       # ...and at least this many callers

PAGES = [
    ("explorer", "Call graph explorer"),
    ("pyramid", "The pyramid"),
    ("headers", "Subsystem and header map"),
    ("scatter", "Size and callers"),
    ("treemap", "Where the remaining work is"),
]
NOTES_PAGES = [("blockers", "Bytes by blocker"), ("distance", "Size and distance")]


@dataclass
class Func:
    """One function of the boot ELF's .text."""

    name: str
    addr: int = 0
    size: int = 0
    handwritten: bool = False
    indirect: int = 0                               # number of jalr
    calls: set[str] = field(default_factory=set)    # names from jal, and j out of the function
    refs: dict[str, None] = field(default_factory=dict)     # symbols it addresses, in order


# --------------------------------------------------------------------------- #
# The retail split
# --------------------------------------------------------------------------- #
LABEL = re.compile(r"\s*([gda])label (\S+)")
INSTRUCTION = re.compile(r"\s*/\* \S+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)")
DATA_LABEL = re.compile(r"dlabel (\S+)")
DATA_WORD = re.compile(r".*\.word ([\w$]+)")
DATA_STRING = re.compile(r'.*\.asciz "(\d+)([A-Za-z_]\w*)"')


def parse_text(lines, scored) -> dict[str, Func]:
    """Functions of the monolithic split, in address order.

    Splat writes dlabel for a few functions too, and for the data in between, so
    a dlabel counts only when the report scores it. An alabel is an entry point
    inside a function; a call to it counts as a call to that function. The word
    in each instruction's comment (its retail bytes) is matched but not kept.
    """
    funcs: dict[str, Func] = {}
    entries: dict[str, str] = {}
    current = None
    handwritten = False
    for line in lines:
        if line.startswith("/* Handwritten function"):
            handwritten = True
        elif match := LABEL.match(line):
            if match[1] == "a":
                if current:
                    entries[match[2]] = current.name
            elif match[1] == "g" or match[2] in scored:
                current = funcs[match[2]] = Func(match[2], handwritten=handwritten)
                handwritten = False
        elif line.startswith(("endlabel", "enddlabel")):
            current = None
        elif current and (match := INSTRUCTION.match(line)):
            add_instruction(current, int(match[1], 16), match[2], match[3].strip())
    for func in funcs.values():
        targets = {entries.get(name, name) for name in func.calls}
        func.calls = {name for name in targets if name in funcs and name != func.name}
    return funcs


def add_instruction(func: Func, addr: int, opcode: str, operands: str) -> None:
    func.addr = func.addr or addr
    func.size += 4
    if opcode == "jal" or (opcode == "j" and not operands.startswith(".L")):
        func.calls.add(operands)
    elif opcode == "jalr":
        func.indirect += 1
    func.refs.update(dict.fromkeys(re.findall(r"%lo\(([A-Za-z_][\w$]*)", operands)))


def parse_data(lines, funcs) -> tuple[dict[str, list[str]], dict[str, str]]:
    """Function tables (label -> the functions it lists) and class names (label -> class).

    g++ 2.95 stores a class's name with its length in front, "5cEm00".
    """
    tables, classes = defaultdict(list), {}
    label = None
    for line in lines:
        if match := DATA_LABEL.match(line):
            label = match[1]
        elif (match := DATA_WORD.match(line)) and match[1] in funcs:
            tables[label].append(match[1])
        elif (match := DATA_STRING.match(line)) and len(match[2]) == int(match[1]):
            classes.setdefault(label, match[2])
    return dict(tables), classes


def links_by_address(funcs, tables) -> dict[str, set[str]]:
    """Functions each function names without a direct call: by pointer, or in a table it reads."""
    links = {}
    for func in funcs.values():
        named = {name for ref in func.refs for name in [ref, *tables.get(ref, ())] if name in funcs}
        links[func.name] = named - {func.name}
    return links


def heights(calls: dict[str, set[str]]) -> dict[str, int]:
    """Call-graph height: 0 calls nothing, else one more than the highest callee.

    Functions that call each other in a loop share a height (Tarjan's strongly
    connected components, iterative because the chains are deep).
    """
    index: dict[str, int] = {}
    low: dict[str, int] = {}
    height: dict[str, int] = {}
    stack: list[str] = []
    for root in calls:
        if root in index:
            continue
        index[root] = low[root] = len(index)
        stack.append(root)
        work = [(root, iter(sorted(calls[root])))]
        while work:
            name, callees = work[-1]
            for callee in callees:
                if callee not in index:
                    index[callee] = low[callee] = len(index)
                    stack.append(callee)
                    work.append((callee, iter(sorted(calls[callee]))))
                    break
                if callee not in height:            # still on the stack
                    low[name] = min(low[name], index[callee])
            else:
                work.pop()
                if work:
                    low[work[-1][0]] = min(low[work[-1][0]], low[name])
                if low[name] == index[name]:
                    loop = stack[stack.index(name):]
                    del stack[-len(loop):]
                    below = {callee for member in loop for callee in calls[member]} - set(loop)
                    top = 1 + max((height[callee] for callee in below), default=-1)
                    height.update(dict.fromkeys(loop, top))
    return height


# --------------------------------------------------------------------------- #
# What the repo knows about each function
# --------------------------------------------------------------------------- #
def read_json(path: str) -> dict:
    return json.loads((ROOT / path).read_text())


def rename_to_symbol_addrs(funcs: dict[str, Func], text: str) -> dict[str, str]:
    """Display names: config/symbol_addrs.txt's, where the split is older than a rename."""
    names = {
        int(match[2], 16): match[1]
        for match in re.finditer(r"^([\w$]+) = (0x[0-9A-Fa-f]+);", text, re.M)
    }
    return {func.name: names.get(func.addr, func.name) for func in funcs.values()}


def read_units(config: dict) -> dict[int, str]:
    """C unit of each carved function, by address."""
    return {
        int(entry["vaddr"], 16): entry["tu"]
        for entry in config["carved_funcs"]
        if entry.get("vaddr") and entry.get("tu")
    }


@dataclass(frozen=True)
class Score:
    """The report's entry for one function."""

    matched: bool
    place: tuple[str, int]      # C unit without its extension ("" for assembly), and size


def read_scores(report: dict) -> dict[str, Score]:
    """Scores by function name. Overlay units are left out."""
    scores = {}
    for unit in report["units"]:
        if unit["name"].startswith("rel/"):
            continue
        source = unit["name"] if unit["name"].startswith("src/") else ""
        for func in unit.get("functions", []):
            matched = func.get("fuzzy_match_percent", 0) == 100
            scores[func["name"]] = Score(matched, (source, int(func["size"])))
    return scores


def match_status(funcs, scores: dict[str, Score], units: dict[int, str]) -> dict[str, bool]:
    """Whether each function matches retail.

    A function renamed since the report was made is found by its unit and size.
    """
    renamed = defaultdict(set)
    for name in scores.keys() - funcs.keys():
        renamed[scores[name].place].add(scores[name].matched)
    matched = {}
    for func in funcs.values():
        if func.name in scores:
            matched[func.name] = scores[func.name].matched
            continue
        source = units.get(func.addr, "").rpartition(".")[0]
        found = renamed[source, func.size]
        if len(found) != 1:
            sys.exit(f"code_views: progress/report.json has no score for {func.name}; regenerate "
                     f"the older of the two: asm/ with scripts/resplat.sh, or the report with "
                     f"scripts/progress.sh")
        matched[func.name] = next(iter(found))
    return matched


def group_by_name(name: str) -> str | None:
    return next((group for group, prefix in PREFIXES if re.match(prefix, name)), None)


def vtable_classes(funcs, tables, classes) -> dict[str, str]:
    """Class of each function that sits in exactly one class's vtable.

    One of a vtable's first two entries is the class's type-info function. It loads the names of
    its base classes first and its own last.
    """
    own = {}
    for func in funcs.values():
        for ref in func.refs:
            if ref in classes:
                own[func.name] = classes[ref]
    found = defaultdict(set)
    for members in tables.values():
        owner = next((own[name] for name in members[:2] if name in own), None)
        if owner:
            for name in members:
                found[name].add(owner)
    return {name: next(iter(owners)) for name, owners in found.items() if len(owners) == 1}


def assign_groups(funcs, vtable) -> dict[str, tuple[str, str]]:
    """Subsystem of each function, and the evidence it rests on, strongest first."""
    categories = read_json("progress/function_categories.json")["categories"]
    subsystems = read_json("progress/unit_subsystems.json")["subsystems"]
    listed = {
        int(addr, 16): family
        for table in (subsystems, categories)
        for family, addrs in table.items()
        for addr in addrs
    }
    groups = {}
    for func in funcs.values():
        if func.addr in listed:
            groups[func.name] = FAMILY_TO_GROUP[listed[func.addr]], "progress/ table"
        elif group := group_by_name(vtable.get(func.name, "")):
            groups[func.name] = group, "retail vtable"
        elif group := group_by_name(func.name):
            groups[func.name] = group, "name"
    return groups | neighbour_groups(funcs, groups)


def neighbour_groups(funcs, groups, nearest=7, reach=0x4000, agree=4) -> dict:
    """Units are contiguous in the ELF, so a function with no evidence of its own
    takes the group that `agree` of its `nearest` placed neighbours share, counting
    only those within `reach` bytes."""
    placed = [func for func in funcs.values() if func.name in groups]
    addrs = [func.addr for func in placed]
    found = {}
    for func in funcs.values():
        if func.name in groups:
            continue
        at = bisect.bisect(addrs, func.addr)
        near = sorted(placed[max(0, at - nearest):at + nearest],
                      key=lambda other: abs(other.addr - func.addr))[:nearest]
        votes = Counter(groups[other.name][0] for other in near
                        if abs(other.addr - func.addr) < reach)
        group, count = votes.most_common(1)[0] if votes else ("unknown", 0)
        found[func.name] = (group, "neighbours") if count >= agree else ("unknown", "none")
    return found


def declaring_headers(display, vtable) -> dict[str, str]:
    """Header that declares each function (the first by name if several do), or that is
    named after its class."""
    headers = {path.name: path.read_text() for path in (ROOT / "include/godhand").glob("*.h")}
    declared = {}
    for header, text in sorted(headers.items()):
        for name in re.findall(r"^[A-Za-z][\w \*]*?[ \*](\w+)\([^;{]*\);", text, re.M):
            declared.setdefault(name, header)
    home = {}
    for name, shown in display.items():
        by_class = vtable.get(name, "") + ".h"
        if header := declared.get(shown) or (by_class if by_class in headers else None):
            home[name] = header
    return home


# --------------------------------------------------------------------------- #
# The optional notes file
# --------------------------------------------------------------------------- #
def parse_distance(text: str) -> tuple[int, bool]:
    """count_diff.py's line -> (distance, whether the lengths agree).

    For different lengths the script counts no words; the distance is then only
    the difference in length.
    """
    if text == "matches retail":
        return 0, True
    if match := re.fullmatch(r"(\d+) words? differs? \(of \d+\)", text):
        return int(match[1]), True
    if match := re.fullmatch(r"(\d+) for (\d+) instructions", text):
        return abs(int(match[1]) - int(match[2])), False
    raise ValueError(f"not a count_diff.py result: {text!r}")


NOTE_FIELDS = {"count_diff", "blocker", "note"}


def read_notes(path: Path, names) -> dict[str, dict]:
    try:
        notes = json.loads(path.read_text())
        if not isinstance(notes, dict):
            raise ValueError("the top level must be an object keyed by function name")
        for name, note in notes.items():
            if name not in names:
                raise ValueError(f"the split has no function {name}")
            if not isinstance(note, dict) or not set(note) <= NOTE_FIELDS:
                raise ValueError(f"{name}: the fields are {', '.join(sorted(NOTE_FIELDS))}")
            if not all(isinstance(value, str) for value in note.values()):
                raise ValueError(f"{name}: every field must be a string")
            if note.get("count_diff"):
                note["distance"], note["same_length"] = parse_distance(note["count_diff"])
    except (OSError, ValueError) as error:
        sys.exit(f"code_views: {path}: {error}")
    return notes


# --------------------------------------------------------------------------- #
# The pages
# --------------------------------------------------------------------------- #
def collect(notes_path: Path | None) -> dict:
    """Everything the pages show: one list per property, indexed by function."""
    monolithic = ROOT / "asm/cod/000000.s"
    if not monolithic.exists():
        sys.exit("code_views: asm/cod/000000.s is missing; run scripts/resplat.sh first")
    scores = read_scores(read_json("progress/report.json"))
    with monolithic.open() as lines:
        funcs = parse_text(lines, scores)
    data_lines = (
        line for path in sorted((ROOT / "asm/data/cod").glob("*.s")) for line in path.open()
    )
    tables, classes = parse_data(data_lines, funcs)

    units = read_units(read_json("compile_config.json"))
    matched = match_status(funcs, scores, units)
    display = rename_to_symbol_addrs(funcs, (ROOT / "config/symbol_addrs.txt").read_text())
    vtable = vtable_classes(funcs, tables, classes)
    groups = assign_groups(funcs, vtable)
    home = declaring_headers(display, vtable)
    height = heights({name: func.calls for name, func in funcs.items()})
    links = links_by_address(funcs, tables)
    slots = Counter(name for members in tables.values() for name in members)
    notes = read_notes(notes_path, funcs) if notes_path else {}

    def status(func: Func) -> int:
        if matched[func.name]:
            return MATCHED
        if "distance" in notes.get(func.name, {}):
            return DRAFT
        return IN_C_UNIT if func.addr in units else ASM_ONLY

    def header_node(func: Func) -> tuple[str, str]:
        group = groups[func.name][0]
        if func.name in home:
            return home[func.name], ""
        label = GROUPS[GROUP_KEYS.index(group)][1]
        return f"{label}, 0x{func.addr >> 16:02X}xxxx, no header", group

    index = {name: at for at, name in enumerate(funcs)}
    nodes = {node: at for at, node in enumerate(dict.fromkeys(map(header_node, funcs.values())))}
    node_bytes = defaultdict(Counter)
    for func in funcs.values():
        node_bytes[header_node(func)][groups[func.name][0]] += func.size

    every = list(funcs.values())
    data = {
        "name": [display[func.name] for func in every],
        "addr": [func.addr for func in every],
        "size": [func.size for func in every],
        "status": [status(func) for func in every],
        "height": [height[func.name] for func in every],
        "group": [GROUP_KEYS.index(groups[func.name][0]) for func in every],
        "basis": [groups[func.name][1] for func in every],
        "unit": [units.get(func.addr, "") for func in every],
        "node": [nodes[header_node(func)] for func in every],
        "slots": [slots[func.name] for func in every],
        "indirect": [func.indirect for func in every],
        "handwritten": [int(func.handwritten) for func in every],
        "calls": [sorted(index[name] for name in func.calls) for func in every],
        "links": [sorted(index[name] for name in links[func.name] - func.calls) for func in every],
        "groups": [label for _, label, _ in GROUPS],
        "nodes": [
            [label, GROUP_KEYS.index(node_bytes[label, group].most_common(1)[0][0])]
            for label, group in nodes
        ],
        "smallBytes": SMALL_BYTES,
        "wideCallers": WIDE_CALLERS,
    }
    if notes_path:
        add_notes(data, every, notes)
    return data


def add_notes(data: dict, every: list[Func], notes: dict[str, dict]) -> None:
    open_notes = [
        notes.get(func.name, {}) if state != MATCHED else {}
        for func, state in zip(every, data["status"])
    ]
    weight = Counter()
    for func, note in zip(every, open_notes):
        if note.get("blocker"):
            weight[note["blocker"]] += func.size
    data["blockers"] = [label for label, _ in weight.most_common()] + ["No recorded blocker"]
    data["blocker"] = [
        -1 if state == MATCHED
        else data["blockers"].index(note.get("blocker") or "No recorded blocker")
        for note, state in zip(open_notes, data["status"])
    ]
    data["note"] = [note.get("note", "") for note in open_notes]
    data["distance"] = [note.get("distance", -1) for note in open_notes]
    data["sameLength"] = [int(note.get("same_length", False)) for note in open_notes]
    data["countDiff"] = [note.get("count_diff", "") for note in open_notes]


def noticed(data: dict) -> dict[str, str]:
    """The figures each page quotes. Computed here so they can't drift from the data."""
    size, status, height, group = (data[key] for key in ("size", "status", "height", "group"))
    every = range(len(size))
    left = [i for i in every if status[i] != MATCHED]
    callers = Counter(callee for calls in data["calls"] for callee in calls)
    linked = {callee for links in data["links"] for callee in links}

    def total(members) -> int:
        return sum(size[i] for i in members)

    def share(part, whole) -> str:
        return f"{100 * total(part) / (total(whole) or 1):.0f}%"

    def matched_share(members) -> str:
        return share([i for i in members if status[i] == MATCHED], members)

    uncalled = [i for i in every if not callers[i]]
    in_table = [i for i in uncalled if data["slots"][i]]
    unreached = [i for i in uncalled if not data["slots"][i] and i not in linked]
    low = [i for i in every if height[i] <= 3]
    high = [i for i in every if height[i] >= 16]
    between = Counter(
        (group[i], group[callee]) for i in every for callee in data["calls"][i]
    )
    known = len(GROUPS) - 1
    (source, target), most = max(
        ((pair, count) for pair, count in between.items()
         if pair[0] != pair[1] and known not in pair),
        key=lambda item: item[1],
    )
    cri = GROUP_KEYS.index("cri")
    into_cri = sum(n for (a, b), n in between.items() if b == cri and a != cri)
    small = [i for i in left if is_small_and_wide(data, i, callers[i])]
    widest = max(left, key=lambda i: callers[i], default=None)
    by_group = sorted(
        ([i for i in left if group[i] == g] for g in range(known)), key=total, reverse=True
    )
    placed = [(data["groups"][group[members[0]]], members) for members in by_group if members]
    unknown = [i for i in left if group[i] == known]
    biggest = sorted(left, key=lambda i: -size[i])[:20]
    basis = Counter(data["basis"])
    out = {
        "index": f"{len(size):,} functions, {sum(size):,} bytes, "
                 f"{sum(map(len, data['calls'])):,} caller and callee pairs. Not matched: "
                 f"{len(left):,} functions, {total(left):,} bytes. Subsystem by neighbours only: "
                 f"{basis['neighbours']:,} functions; not known: {basis['none']:,}.",
        "explorer": f"{len(uncalled):,} functions have no direct caller. {len(in_table):,} of them "
                    f"sit in a function table; {len(unreached):,} have no caller, table or pointer "
                    f"that the split shows. The targets of {sum(data['indirect']):,} indirect "
                    f"calls (jalr) aren't known here.",
        "pyramid": f"Heights 0 to 3 hold {100 * len(low) / len(size):.0f}% of the functions and "
                   f"{share(low, every)} of the bytes. Heights 16 and up hold "
                   f"{100 * len(high) / len(size):.0f}% of the functions and {share(high, every)} "
                   f"of the bytes. By bytes, heights 0 to 3 are {matched_share(low)} matched and "
                   f"heights 16 and up {matched_share(high)}.",
        "headers": f"The most calls between two known subsystems go from "
                   f"{data['groups'][source]} into {data['groups'][target]}: {most:,} caller and "
                   f"callee pairs, against {between[target, source]:,} the other way. CRI "
                   f"middleware has {between[cri, cri]:,} pairs inside it and {into_cri:,} coming "
                   f"in from outside.",
        "scatter": f"{len(small)} unmatched functions ({total(small):,} bytes) are under "
                   f"{SMALL_BYTES:,} bytes with {WIDE_CALLERS} or more callers, leaving out "
                   f"hand-written assembly."
                   + ("" if widest is None else f" The unmatched function with the most callers "
                      f"is {data['name'][widest]}, with {callers[widest]:,}."),
        "treemap": f"{total(left):,} bytes aren't matched. By subsystem, the most are: "
                   + (", ".join(f"{label} ({total(part):,})" for label, part in placed[:3])
                      or "none")
                   + f"; {total(unknown):,} are in functions whose subsystem isn't known. The 20 "
                   f"biggest functions are {share(biggest, left)} of what's left.",
    }
    if "blockers" in data:
        none = [i for i in left if data["blocker"][i] == len(data["blockers"]) - 1]
        drafts = [i for i in left if data["distance"][i] >= 0]
        exact = [i for i in drafts if data["distance"][i] == 0 and data["sameLength"][i]]
        out["blockers"] = (f"{total(none):,} of the {total(left):,} unmatched bytes have no "
                           f"blocker in the notes file.")
        out["distance"] = (f"Drafts with a distance in the notes file: {len(drafts)}. Matching "
                           f"retail: {len(exact)}.")
    return out


def is_small_and_wide(data: dict, i: int, callers: int) -> bool:
    return (data["size"][i] < SMALL_BYTES and callers >= WIDE_CALLERS
            and not data["handwritten"][i])


def render(data: dict, notes: dict[str, str], out: Path) -> list[Path]:
    """Write one self-contained page per view, plus the index."""
    pages = PAGES + (NOTES_PAGES if "blockers" in data else [])
    style = (HTML / "common.css").read_text()
    script = (HTML / "common.js").read_text()
    payload = json.dumps(data, separators=(",", ":")).replace("<", "\\u003c")
    out.mkdir(parents=True, exist_ok=True)
    for name, _ in NOTES_PAGES:     # don't leave pages from an earlier run with --notes
        (out / f"{name}.html").unlink(missing_ok=True)

    def page(name: str, title: str, body: str) -> Path:
        links = "".join(
            f'<a href="{key}.html"{" class=on" if key == name else ""}>{label}</a>'
            for key, label in [("index", "Index"), *pages]
        )
        path = out / f"{name}.html"
        path.write_text(
            '<!DOCTYPE html>\n<html lang="en"><head><meta charset="utf-8">'
            '<meta name="viewport" content="width=device-width,initial-scale=1">'
            f"<title>{title}</title>\n<style>\n{style}</style></head>\n"
            f"<body><nav><b>God Hand code views</b>{links}</nav>\n"
            f"<main>\n{body}</main></body></html>\n"
        )
        return path

    written = []
    for name, title in pages:
        body = (HTML / f"{name}.html").read_text()
        markup, _, code = body.partition("<script>")
        noticed_card = f'<div class="card note">Noticed: {notes[name]}</div>\n'
        written.append(page(name, title, (
            f"<h1>{title}</h1>\n{markup}{noticed_card}"
            f"<script>const D = {payload};</script>\n<script>\n{script}</script>\n<script>{code}"
        )))
    cards = "".join(
        f'<div class="card"><h2><a href="{name}.html">{title}</a></h2><p>{notes[name]}</p></div>\n'
        for name, title in pages
    )
    intro = f"<h1>God Hand code views</h1>\n<p class=sub>{notes['index']}</p>\n"
    written.append(page("index", "God Hand code views", intro + cards))
    return written


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--notes", type=Path, help="JSON file of your own working notes")
    parser.add_argument("--out", type=Path, default=ROOT / "build/code_views",
                        help="where to write the pages (default: build/code_views)")
    source = parser.add_mutually_exclusive_group()
    source.add_argument("--save-data", type=Path, metavar="FILE",
                        help="write the data to FILE and render nothing")
    source.add_argument("--from-data", type=Path, metavar="FILE",
                        help="render from a file --save-data wrote, without asm/")
    args = parser.parse_args()
    if args.save_data:
        if args.notes:      # the saved file is published; notes are private
            sys.exit("code_views: --save-data does not take --notes")
        args.save_data.write_text(json.dumps(collect(None), separators=(",", ":")) + "\n")
        print(f"wrote {args.save_data}")
        return
    out = args.out.resolve()
    # render() deletes pages in --out, so keep it away from tracked files
    if out.is_relative_to(ROOT) and not out.is_relative_to(ROOT / "build"):
        sys.exit("code_views: --out must be under build/ or outside the repo")
    if args.from_data:
        if args.notes:
            sys.exit("code_views: --from-data does not take --notes")
        data = json.loads(args.from_data.read_text())
    else:
        data = collect(args.notes)
    notes = noticed(data)
    written = render(data, notes, args.out)
    for name, text in notes.items():
        print(f"{name}: {text}")
    index = written[-1]
    shown = index.relative_to(ROOT) if index.is_relative_to(ROOT) else index
    print(f"wrote {len(written)} pages; open {shown}")


if __name__ == "__main__":
    main()
