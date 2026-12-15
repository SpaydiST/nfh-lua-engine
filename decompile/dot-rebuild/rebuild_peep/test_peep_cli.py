"""Check the line protocol of the newly built Peep adapter only."""
import subprocess
import sys
from pathlib import Path


def run(cli, text, *args):
    return subprocess.run([cli, *args], input=text, capture_output=True, timeout=5)


def verify(cli):
    good = run(cli, (
        b"# host observes a fartbag\r\n"
        b"script step\r\n"
        b"script step\n"
        b"lir/sofa variant lir/sofa_fartbag\n"
        b"script step"  # Exercise final line without a separator.
    ))
    expected = (
        "stepped\t2\t0\t0\t3\n"
        "branch\tscript\tsofa_entry\t\n"
        "opaque\t0x437f70\trequest\tsofa\n"
        "opaque\t0x479f10\trequest\t\n"
        "waiting\t2\t0\t0\t1\n"
        "need_observation\tlir/sofa\tvariant\t\n"
        "observed\t2\t0\t0\t0\n"
        "stepped\t1\t2\t0\t7\n"
        "branch\tscript\tfartbag\t\n"
        "opaque\t0x47b350\tcallback\t\n"
        "use\tlir/sofa_fartbag\tsurprise\t\n"
        "reaction_begin\tlir/sofa_fartbag\t\t\n"
        "reaction_leave\tlir/sofa_fartbag\tleave\t\n"
        "reaction_end\tlir/sofa_fartbag\t\t\n"
        "deferred_replace\tlir/sofa_fartbag\treplace\tlir/sofa\n"
    )
    assert good.returncode == 0, good.stderr
    assert good.stdout.decode().replace("\r\n", "\n") == expected, good.stdout

    for bad in (b"xx\n", b"a b c d\n", b"a" * 256, b"a" * 256 + b"\n", b"script step\0\n"):
        p = run(cli, bad)
        assert p.returncode == 2 and not p.stdout and p.stderr, (bad, p)
    invalid = run(cli, b"script invalid\n")
    assert invalid.returncode == 0 and invalid.stdout.strip() == b"invalid_input\t0\t0\t0\t0"
    assert run(cli, b"").returncode == 0

    combined = run(cli, Path(__file__).with_name("binoculars.events").read_bytes(), "--recipes=guide-projection")
    assert combined.returncode == 0, combined.stderr
    before_install, _, after_install = combined.stdout.decode().replace("\r\n", "\n").partition(
        "remove_object\tkit/binoculars\tremove\t\n"
        "inventory_delta\tbin\twoody\t-1\n"
        "place_object\tkit/binoculars_glue\tingredient_room\t3\n"
        "animation\tkit/binoculars_glue\tms2\t\n"
        "sound_request\tworld\tinstall\t0\n"
    )
    assert before_install and after_install, combined.stdout
    assert "use\tkit/binoculars\tbin\twoody\n" in before_install
    assert "use\tkit/binoculars_glue\tpeep_glue\t\nreaction\tkit/binoculars_glue\t\t\n" in after_install

    supplied = Path(__file__).with_name("provided_archive.events").read_bytes()
    actual = run(cli, supplied, "--recipes=provided-archive")
    assert actual.returncode == 0, actual.stderr
    expected_order = (
        "use\tlir/sofa\tfartbag\twoody\n",
        "remove_object\tlir/sofa\tremove\t\ninventory_delta\tfartbag\twoody\t-1\n",
        "place_object\tlir/sofa_fartbag\tingredient_room\t\nsound_request\tworld\tinstall\t0\n",
        "use\tkit/binoculars\tsuperglue\twoody\n",
        "remove_object\tkit/binoculars\tremove\t\ninventory_delta\tsuperglue\twoody\t-1\n",
        "place_object\tkit/binoculars_glue\tingredient_room\t\nsound_request\tworld\tinstall\t0\n",
        "use\tlir/sofa_fartbag\tsurprise\t\n",
        "reaction_leave\tlir/sofa_fartbag\tleave\t\n",
        "use\tkit/binoculars_glue\tpeep_glue\t\n",
    )
    trace = actual.stdout.decode().replace("\r\n", "\n")
    pos = 0
    for event in expected_order:
        found = trace.find(event, pos)
        assert found >= 0, (event, trace)
        pos = found + len(event)
    assert "animation\tkit/binoculars_glue" not in trace
    assert "inventory_delta\t" not in run(cli, supplied).stdout.decode()


if __name__ == "__main__":
    verify(sys.argv[1])
