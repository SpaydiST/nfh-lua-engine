# Build 84 · reconstructed userdata

This portable application component implements level and episode progression for a rebuilt engine. It does not depend on Windows or on the original executable. The import path reuses the repository's header-only UTF-16 decoder in `../rebuild_loader/xml_text_decode.hpp`.

- `UserData.hpp`, `UserData.cpp`: `nfh::b84::rebuild::UserData`.
- `UserData_test.cpp`: deterministic behavior, strict parser, and filesystem tests.
- `CMakeLists.txt`: C++17 static library target `nfh_rebuild_userdata`.

## Use

The engine constructs a `Catalog` with its real level/set definitions (or imports a normalized catalog with `parseCatalogXml`). It passes a directory reserved for the rebuilt game to `load` and `save`. A missing profile starts from definitions. After a successful run, use `recordRun(levelId, {true, perfect, score})` and then save. A failed, locked or unknown run is rejected; the rebuilt run adapter retains the best score and perfect status. Accepted runs immediately apply the set progression pass. Call `refreshProgress()` to apply that pass independently to an imported snapshot. `reset()` restores the original catalog; follow with `save()` to persist reset. Pointers from `findLevel` and `findSet` are invalidated by load/reset. Instances are not thread-safe.

Files and UI are intentionally separate. `writeXml()` and `readXml()` permit a game host to use its own filesystem adapter. An invalid profile raises `UserDataError` without partially modifying live state. The file adapter stages complete XML in a sibling temporary directory, then replaces via C++17 filesystem rename. No cross-process locking or power-loss durability is promised. Create the target directory before saving.

## Normalized catalog example

```xml
<leveldata schema="1">
  <set name="tutorial" state="playable" nextset="livingroom"/>
  <set name="livingroom" state="playable" nextset="attic"/>
  <set name="attic" state="locked"/>
  <level name="training" set="tutorial" state="playable"/>
  <level name="puzzle1" set="livingroom" state="playable" reachable="120" quota="100" minquota="60" time="180"/>
  <level name="puzzle2" set="attic" state="locked"/>
</leveldata>
```

Element names, attributes and states are case-sensitive. Use the original spelling `set`; `levelset` is accepted only as an alias for the earlier rebuilt prototype. Only flat, self-closing records are accepted. Names may contain UTF-8 characters and predefined XML escapes; external entities, DTDs and numeric character references are not supported. The root must identify schema 1. The parser bounds input to 1 MiB and 16,384 records. The catalog constructor rejects duplicate names, unknown groups, invalid states, nextset cycles and dangling nextset references.

The output `userdata.rebuild.xml` uses the observed logical fields: set name/state, and level name/state/score/quota. Catalog metadata (reachable, minquota, time and membership) remains separate. Valid records for levels that the current catalog does not know are ignored. Duplicate modern records are rejected. Normal load/save does not discover, read or replace original `userdata.ngh`.

## Optional one-way migration

Construct a UserData with the exact source catalog. Use an explicit copy of the input save and a separate existing empty directory reserved for the rebuild. The input directory itself is rejected:

```cpp
UserData profile(catalog);
profile.importBuild84Profile(selectedFile, rebuiltDirectory);
// After success, normal load(rebuiltDirectory) sees userdata.rebuild.xml.
```

The source is opened for reading only. A complete validated XML file is staged on the destination filesystem, then published with a hard link. No existing destination profile is replaced, even if one appears during staging. Use a hard-link-capable destination (e.g. NTFS); unsupported filesystems fail rather than fall back to overwriting. The in-memory profile is updated only after publication. An unreadable or malformed input, a mismatched catalog or an existing destination raises UserDataError. No original save is rewritten or generated.

For in-memory processing, `readBuild84Ngh(packedBytes)` takes the whole packed file, not decoded XML. It only accepts the traced Build 84 writer shape, matching all catalog IDs in order, not arbitrary mods or partial saves. It does not recalculate medals or overwrite catalog metadata. The stream has no known integrity tag; structural validation does not establish authenticity. Tests use synthetic packed vectors, not private player saves. Real-save compatibility remains to be verified.

## Evidence, reconstructed choices and limits

`App_progress.cpp` has the XML writer at 0x40c350, the progress overlay at 0x40ca40, and the level-definition reader at 0x40d170. The writer emits separate levelset and level state domains (4 is bronze for a set, perfect for a level); this distinction is enforced. Its save/reset control flow is backed by calls at 0x40eb00 and 0x401f70. It is not safe to infer the original on-disk file format from XML-writer calls alone: the rebuilt filename and explicit schema distinguish this implementation from the original profile.

Static disassembly of the supplied Build 84 PE32 confirmed the set pass at 0x40c6d0. It skips catalog set index 0 and opens the following vector entry if the immediately preceding eligible set is at least half completed. XML nextset remains metadata: it does not select the unlock target in this pass. Medal tests and the machine-code evidence are in BUILD84_EVIDENCE.md.

The host still supplies completion and perfect decisions; this component does not reimplement in-level scoring or its HUD. The rebuilt adapter runs the pass after an accepted run. In the PE, the confirmed caller is the profile writer at 0x40c381.

Use `writeBuild84XmlPayload()` only for diagnostic logical XML stream bytes. It calculates awards on a copy and produces UTF-16LE with a BOM. It intentionally does not create, encode or modify any .ngh file. See NGH_TRACE.md for static read-path evidence and limits.

## Build and verification

Windows with the Visual Studio CMake generator:

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Portable direct build:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O2 UserData.cpp UserData_test.cpp -o userdata_test
./userdata_test
```

GCC build and tests were run on Linux. No Windows runtime or original game playthrough was performed for this component.

## Explicit Build 84 import (does not run at startup)

The opt-in `NFH_ENABLE_PROFILE_IMPORT_CLI` CMake target builds a separate
`nfh84_import_profile` command:

```text
nfh84_import_profile DATA_DIRECTORY ORIGINAL_NGH REBUILT_PROFILE_DIRECTORY
```

Pass a file from the matching Build 84 catalog and a different existing
directory on a filesystem that supports hard links. The command creates
`userdata.rebuild.xml` only if no destination profile exists. It never writes
the source; a malformed or mismatched profile does not create an output.
It does not generate native-format saves or claim every release's profile
format is compatible. This CLI is not called by either game executable.
