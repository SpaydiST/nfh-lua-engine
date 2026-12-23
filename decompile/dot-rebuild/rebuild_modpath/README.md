# Routes from your own modloader.bnd

[Русский](README.ru.md)

The rebuild opens `data/modloader.bnd` and reads
`level_peep/neighbor_path.json`. **Extra** level actors walk it. In the supplied
Job Effect that is `neighbor2`: he goes to `anc/ark`, then to
`room4/stuk_point`, hammers (`stuk`) and starts over. Before this he was not
even drawn.

This is the Second Neighbor mod's format, not a part of the original
`game.exe`. In the mod an edited JSON wins over `routine.nsc`; the rebuild reads
only the JSON.

## What it understands

| In the file | Support |
| --- | --- |
| `start`, `loop`, `paths`, `next` (a name or `{"go": ...}`) | yes |
| `approach`, `walk_to`, `step_to` | yes, with `"enter": false` and an object in the same room |
| `use` / `act` with `"object": "self"` | yes, the action comes from `objects.xml` |
| `checkpoint`, `resume`, `state`, `note` | accepted, no effect on the route |
| conditions, `wait`, `react`, `enter`, doors, other objects and the rest | not yet |

An unsupported step is never skipped silently. That actor's whole route is
refused, he stands where `level.xml` put him, and the reason goes to the
diagnostic window notice and `RunSession::modCast()->notes`. The `guard` route
in the supplied file is unused because `level.xml` does not place him.

## The other eleven levels

Pie, Bath, Piano, Art, Suntan, Pig, Barbecue, Laundry, Fitness, DIY and Hunter
run on one shared executor, `rebuild_host/route_stock_host.cpp`. The neighbor
follows the mod's `neighbor_path.json`; objects, pranks, points and pictures
come from the game data. Peep, Sofa and Mail keep their own exact hosts.

The routes are a copy in `authored_routes.hpp`, made by
`python extract_routes.py path/to/modloader.bnd`. The archive is only read, and
editing it later changes nothing until you run the script and build again.

The supplied `leveldata.xml` lists three levels, so make a copy of the data that
lists all fourteen and start the rebuild with it:

```powershell
python make_campaign_data.py C:/Games/build/data C:/tmp/nfh-data
```

Four levels are repaired in memory, never in a file (`route_program.hpp`):

- Art and Fitness: the noise interrupt lost its way back. This is the same
  repair the mod makes in `NeighborPathCompatibility.h`.
- DIY and Suntan: some exported jumps differ from the native level script. DIY
  walked in circles between the fuse and the ladder; Suntan skipped steps.

Known limits:

- This is the mod's route format, not a tick-exact copy of the native level
  scripts. Timing on these eleven levels was not compared with `game.exe`.
- The Art route asks for `kit/potterswheel_fast`, which has no matching action
  in the data. That one step does nothing.

`--tests routes` checks every level: picture, the neighbor's full loop, pranks,
being caught, the timer from inside the wardrobe, and a won game whose saved
result is read back. The won games are fixed lists of orders in `route_wins.hpp`.
If you change timing on purpose, find new ones with
`test_routes DATA level_pie search`.

## Still missing

- In Peep the route of `neighbor` himself is not read from JSON: he follows the stock
  script. The supplied file matches the stock one, but editing it changes nothing.
- For `level_mail` and `level_sofa` it is the same; their files equal the stock ones.
- Lua scenarios in `scripts/` (minigame and chase in Job Effect, controlling the
  Neighbor in Mail, the chase in Sofa) do not run in the rebuild.
- `99Layer.xml`, `ingame.wav` and the videos in `modloader.bnd` are not connected.

## Nested definitions

The supplied `objects.xml` writes `room4/stuk_point` inside `light1`. The tag
handler in `Loader.dll` (0x10009bf0, branch 0x1000aecf) opens a definition for
every `object`, `actor` and `door` without checking depth, so the point works in
the game. The rebuild's loader used to lose it and now does the same. This was
read on the sending side in `Loader.dll`; the receiver in `game.exe` was not
examined separately.

## Check

```powershell
python build_msvc.py --out C:/tmp/nfh --data C:/Games/build/data --no-host --tests mod_path
```

The test expects the Showcase data with its `modloader.bnd`: first step
500 → 492, contacts 122/412 and 468/412, three 18-tick hits, hammer frames
changing on screen, refusal reasons, and running without an archive or with a
damaged one.
