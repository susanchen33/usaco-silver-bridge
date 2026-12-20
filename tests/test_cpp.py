import itertools
from pathlib import Path
import random
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import trainer


class CppTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which("c++") or shutil.which("g++")
        if compiler is None:
            raise RuntimeError("C++17 compiler required to validate reference programs.")
        cls.directory = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.directory.cleanup)
        cls.executables = {}
        for name in ("segment", "batches", "relay", "template"):
            source = (
                trainer.ROOT / "cpp" / "template.cpp" if name == "template"
                else trainer.ROOT / "drills" / "reference" / (name + ".cpp")
            )
            executable = Path(cls.directory.name) / name
            result = subprocess.run(
                [compiler, "-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror",
                 "-pedantic", str(source), "-o", str(executable)],
                capture_output=True, text=True, timeout=60,
            )
            if result.returncode:
                raise RuntimeError(result.stderr)
            cls.executables[name] = executable

    def run_reference(self, name, data):
        result = subprocess.run(
            [str(self.executables[name])], input=data, capture_output=True,
            text=True, timeout=3,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return int(result.stdout.strip())

    def test_segment_against_quadratic_enumeration(self):
        rng = random.Random(17)
        cases = [([0], 1), ([1], 2), ([2, 3, 1, 4, 2], 5), ([10**9] * 7, 7)]
        cases += [([rng.randrange(12) for _ in range(rng.randrange(1, 9))],
                   rng.randrange(1, 9)) for _ in range(50)]
        for values, modulus in cases:
            expected = max(
                [0] + [r-l for l in range(len(values)) for r in range(l+1, len(values)+1)
                       if sum(values[l:r]) % modulus == 0]
            )
            data = f"{len(values)} {modulus}\n" + " ".join(map(str, values)) + "\n"
            with self.subTest(values=values, modulus=modulus):
                self.assertEqual(self.run_reference("segment", data), expected)

    def test_batches_against_unrestricted_assignment_enumeration(self):
        # Enumerate arbitrary batch assignments, not just sorted consecutive cuts.
        # This independently tests the representation and greedy checker.
        rng = random.Random(23)
        cases = [([1, 2, 8, 9, 10], 2, 3), ([7, 7], 2, 1), ([0, 10**9], 1, 2)]
        for _ in range(30):
            n = rng.randrange(1, 7)
            buses = rng.randrange(1, min(n, 3) + 1)
            capacity = rng.randrange((n + buses - 1) // buses, n + 1)
            cases.append(([rng.randrange(15) for _ in range(n)], buses, capacity))
        for arrivals, buses, capacity in cases:
            expected = max(arrivals) - min(arrivals)
            for assignment in itertools.product(range(buses), repeat=len(arrivals)):
                groups = [[t for t, group in zip(arrivals, assignment) if group == b]
                          for b in range(buses)]
                if all(len(group) <= capacity for group in groups):
                    cost = max((max(g) - min(g) for g in groups if g), default=0)
                    expected = min(expected, cost)
            data = f"{len(arrivals)} {buses} {capacity}\n" + " ".join(map(str, arrivals)) + "\n"
            with self.subTest(arrivals=arrivals, buses=buses, capacity=capacity):
                self.assertEqual(self.run_reference("batches", data), expected)

    def test_relay_against_transitive_closure(self):
        rng = random.Random(41)
        cases = [
            [(0, 0, 2), (2, 0, 2), (4, 0, 0)],
            [(-100000, -100000, 100000), (100000, 100000, 0)],
            [(0, 0, 5), (3, 4, 0)],
        ]
        cases += [
            [(rng.randrange(-8, 9), rng.randrange(-8, 9), rng.randrange(9))
             for _ in range(rng.randrange(1, 9))] for _ in range(40)
        ]
        for stations in cases:
            n = len(stations)
            reach = [
                [(x-u)**2 + (y-v)**2 <= r*r for u, v, _ in stations]
                for x, y, r in stations
            ]
            for k in range(n):
                for i in range(n):
                    for j in range(n):
                        reach[i][j] = reach[i][j] or (reach[i][k] and reach[k][j])
            expected = max(sum(row) for row in reach)
            data = str(n) + "\n" + "\n".join(" ".join(map(str, s)) for s in stations) + "\n"
            with self.subTest(stations=stations):
                self.assertEqual(self.run_reference("relay", data), expected)

    def test_checker_success_mismatch_compile_failure_crash_and_timeout(self):
        root = Path(self.directory.name)
        input_file = root / "case.in"
        expected_file = root / "case.out"
        input_file.write_text("5 5\n2 3 1 4 2\n")
        expected_file.write_text("  4 \n\n")
        source = trainer.ROOT / "drills" / "reference" / "segment.cpp"
        base = [sys.executable, str(trainer.ROOT / "trainer.py"), "check"]

        def check(path, timeout="3"):
            return subprocess.run(
                base + [str(path), "--input", str(input_file), "--expected",
                        str(expected_file), "--timeout", timeout],
                capture_output=True, text=True, timeout=70,
            )

        result = check(source)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("Local test passed", result.stdout)
        expected_file.write_text("5\n")
        result = check(source)
        self.assertEqual(result.returncode, 1)
        self.assertIn("Local test failed", result.stderr)
        bad = root / "bad.cpp"
        bad.write_text("not valid C++")
        result = check(bad)
        self.assertEqual(result.returncode, 1)
        self.assertIn("Compilation failed", result.stderr)
        bad.write_text("int main() { return 7; }\n")
        result = check(bad)
        self.assertEqual(result.returncode, 1)
        self.assertIn("exited with code 7", result.stderr)
        bad.write_text("int main() { for (;;) {} }\n")
        result = check(bad, "1")
        self.assertEqual(result.returncode, 1)
        self.assertIn("timed out", result.stderr)


if __name__ == "__main__":
    unittest.main()
