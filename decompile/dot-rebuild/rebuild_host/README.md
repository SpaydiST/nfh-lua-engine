# Build 84 developer host

The current rebuilt host starts on the episode picker with compatible
media. See [Episode UI](EPISODE_UI.md) for normal controls, input boundaries
and test scope, and [Media packs](MEDIA_ARCHIVES.md) for archive selection.
This is not a validated release.

## Compatible Peep data

Peep runtime checks the live layout, actions and animation references, not
byte identity with the Showcase archive. Supported recipes bind independently
from combine.xml and the available rewards. A missing/conflicting recipe,
unsupported TV repair or unavailable replacement disables its own install
instead of rejecting the whole episode. Optional supported trigger watches
are registered only if the corresponding rule exists. A nonfunctional scene
layout or missing core actor/door/animation dependencies still needs a
compatible implementation; Mail and Sofa retain their profile checks.

Replay the stock and changed-data fixtures with
`python3 verify_three_stage_runtime.py DATA --episodes peep --peep-compat`.
The test edits resource XML and an inventory image mapping, removes optional
trigger files, and tests a broken combination without spending the held item.

## Earlier diagnostic milestones

The following describes the earlier inspection path retained for debugging.
It is not the normal play UI or a current release checklist.
The Win32 executable loads exact gamedata.bnd paths and supports:
- campaign listing and locked-set checks; transactional level/room opening;
- viewing native room placements;
- using a verified actor placement and a single exact native object/speed table
  for a manually stepped in-room walk (no invented speeds, initial animation,
  scope precedence, GUI door picking or animation playback);
- previewing the first explicitly resolved animation frame from gfxdata.bnd
  when there is no alias/scope ambiguity. The thumbnail compositor is a
  developer preview, not a recreation of the full renderer.

Controls: Up/Down episode, Enter open, Left/Right inspect room, A/D queue a
walk to the left/right walk path endpoint, F6 step once. Movement is available
only when pose, speed definitions and room match. Run from a directory with
data/ or pass that directory as the sole argument. No original executable
or original saves are touched.

## Real Peep named-command rehearsal

`verify_showcase_data.py` uses the fingerprinted Showcase `gamedata.bnd` in
place. The Win32 thumbnail UI does not expose these named commands.
`RunSession` starts Woody, approaches authored objects without projecting
their X/Y to the floor, traverses seven paired doors, opens and empties the
Ark, and installs the binocular prank using the earned glue. The player starts
with no glue; each action updates one owner on scheduler completion. The
reopened Ark produces surprise and cannot refill; the ingredient is spent,
the normal binoculars are removed from the named-input model, and the
replacement is placed at `room1 (0,0)` after 24 updates from use start.
In the same world loop, the stock neighbor uses the sofa, walks through
reserved paired doors, approaches the retained inactive normal binoculars
marker, and runs the timed glued action against the actual installed object.
The ordered reaction advances the distinct count to one and progress to 30,
then the delayed result callback runs and the product is retired. A continued
run does not score it a second time. The same test installs and triggers
microwave, sofa, and antenna variants, waits for each real repair/restore,
and checks four distinct traps and 94 measured progress. The microwave
dispatcher supports a verified ordinary-walk interrupt prefix and otherwise
waits; it does not cancel door pairs or arbitrary actions. The named-path
test does not enable catch evaluation and is not a full episode win.

This is a single-actor rehearsal of explicit named input, not a demonstration
of mouse hit testing, native multi-actor concurrency, or normal episode
completion. Explicit door and glue durations are authored. Startup and Ark
resolve `auto` using the rules cross-checked against the supplied Loader.dll;
the test checks the 33-update startup and debits/credits after the timed
actions. Door flags initialize from the loader rules, with conservative
two-endpoint reservation in this host. No item grants or reaction
acknowledgements are injected by this regression. Catch/terminal outcome,
other episodes, the second-neighbor mod, native pointer interaction,
installed-prop rendering and sound, and a real Windows run are separate
release blockers.

Run portable checks with ../verify_rebuild.py. Cross-build using build_dev_host.py
and LLVM-MinGW i686 plus Win32 libz.a. Cross-link success is not a Windows
execution test. Release is blocked on native timing and mouse dispatch,
live placement/render/audio, NPC reactions, scenario completion, and
original-comparable tests.
