from pathlib import Path
import hashlib

root = Path(__file__).resolve().parent
image = root / "CutscenePlayer.exe"
digest = hashlib.sha256(image.read_bytes()).hexdigest()
(root / "PlayerResource.h").write_text(
    '#pragma once\nstatic constexpr char PlayerDigest[]="' + digest + '";\n',
    encoding="ascii",
)
(root / "PlayerResource.rc").write_text('101 RCDATA "CutscenePlayer.exe"\n', encoding="ascii")
