import csv
import unittest
from copy import deepcopy
from parity_gate import GATES, ROOT, WINDOWS_CASES, parse_report


class ParityGate(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with (ROOT / "PARITY_CHECKLIST.tsv").open(encoding="utf-8") as file:
            cls.ids = [row["id"] for row in csv.DictReader(file, delimiter="\t")]

    def empty(self):
        return {"revision": "c" * 40, "rows": {}, "gates": {}}

    def successful(self, n):
        report = self.empty()
        required = WINDOWS_CASES | {case for case in self.ids if case.startswith("E")}
        order = sorted(required) + [case for case in self.ids if case not in required]
        for case in order[:n]:
            report["rows"][case] = {"state": "pass", "original": "fixture",
                                    "test": "test fixture", "windows": "test fixture"}
        report["gates"] = {key: {"met": True, "evidence": "test fixture"} for key in GATES}
        return report

    def test_exact_threshold(self):
        self.assertFalse(parse_report(self.ids, self.successful(45))["eligible"])
        result = parse_report(self.ids, self.successful(46))
        self.assertTrue(result["eligible"])
        self.assertEqual((result["threshold"], result["percent"]), (46, 95.83))
        self.assertEqual(result["engine"], {"passed": 40, "total": 42})
        self.assertEqual(result["episodes"], {"passed": 6, "total": 6})

    def test_incomplete(self):
        report = self.empty()
        report["rows"]["D01"] = {"state": "partial"}
        result = parse_report(self.ids, report)
        self.assertFalse(result["eligible"])
        self.assertEqual(result["states"], {"partial": 1, "unverified": 47})
        self.assertEqual(set(result["open_gates"]), set(GATES))

    def test_no_evidence_no_credit(self):
        report = self.successful(48)
        case = min(WINDOWS_CASES)
        del report["rows"][case]["windows"]
        with self.assertRaisesRegex(ValueError, "windows evidence"):
            parse_report(self.ids, report)
        for key in ("original", "test"):
            value = deepcopy(self.successful(48))
            del value["rows"]["D01"][key]
            with self.assertRaisesRegex(ValueError, f"{key} evidence"):
                parse_report(self.ids, value)

    def test_mandatory_cases(self):
        for case in ("V01", "E06"):
            report = self.successful(48)
            report["rows"][case] = {"state": "partial"}
            with self.assertRaisesRegex(ValueError, "cannot be bypassed"):
                parse_report(self.ids, report)

    def test_gate_independent(self):
        report = self.successful(48)
        report["gates"]["windows"] = {"met": False}
        result = parse_report(self.ids, report)
        self.assertEqual(result["percent"], 100)
        self.assertFalse(result["eligible"])


if __name__ == "__main__":
    unittest.main()
