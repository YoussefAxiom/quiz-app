import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BINARY = Path(tempfile.mkdtemp()) / "program"


def build():
    """Compile main.cpp once with the warnings the project claims to keep clean."""
    return subprocess.run(
        ["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O2", "-o", str(BINARY), str(ROOT / "main.cpp")],
        capture_output=True, text=True,
    )


def run(stdin_text: str):
    return subprocess.run([str(BINARY)], input=stdin_text, capture_output=True, text=True, cwd=ROOT, timeout=30)


class ProgramTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        result = build()
        if result.returncode != 0:
            raise AssertionError(f"build failed:\n{result.stderr}")

    def test_it_builds_without_warnings(self):
        self.assertTrue(BINARY.exists())

    def test_a_full_run_ends_with_a_percentage(self):
        result = run("1\n2\n3\n4\n1\n2\n3\n4\n1\n2\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("%", result.stdout)

    def test_an_answer_outside_1_to_4_is_refused(self):
        result = run("9\n1\n1\n1\n1\n1\n1\n1\n1\n1\n")
        self.assertEqual(result.returncode, 0)
        self.assertIn("Invalid input", result.stdout)


if __name__ == "__main__":
    unittest.main()
