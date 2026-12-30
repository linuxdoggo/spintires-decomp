from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import publish


class PublishingTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        for target in ("integration.ROOT", "publish.ROOT"):
            context = patch(target, self.root)
            context.start()
            self.addCleanup(context.stop)
        self.git = publish.git
        self.git("init", "-q", "-b", "main")
        self.git("config", "user.email", "test@example.invalid")
        self.git("config", "user.name", "Test")
        self.git("commit", "--allow-empty", "-qm", "base")
        self.base = self.git("rev-parse", "HEAD")
        self.git("init", "-q", "--bare", "remote.git")
        self.git("remote", "add", "origin", str(self.root / "remote.git"))
        self.git("push", "origin", "main")
        (self.root / "private").write_text("worker-only")
        self.git("add", "private")
        self.git("commit", "-qm", "local tooling")
        self.local = self.git("rev-parse", "HEAD")
        self.files = {"decomp/src/exe/match_00000010.cpp":"source\n",
                      "decomp/units.d/match_00000010.json":"manifest\n"}
        self.task = dict(unit=dict(name="exe/match_00000010"), targets={"0x00000010": 8})

    def run_publish(self, failure=None):
        with patch("publish.check_origin"), patch("publish.verified_units",
                return_value=[(self.local, self.files, self.task)]), patch("publish.gate", side_effect=failure) as gate:
            publish.publish([self.root], push=True)
        return gate

    def test_scoped_push_and_retry(self):
        self.run_publish().assert_called_once()
        tip = publish.heads()[publish.REF]
        self.assertEqual(publish.heads()["refs/heads/main"], self.base)
        self.assertEqual(self.git("rev-parse", "HEAD"), self.local)
        self.assertEqual(self.git("rev-parse", tip+"^"), self.base)
        self.assertEqual(set(self.git("ls-tree", "-r", "--name-only", tip).splitlines()), set(self.files))
        self.run_publish().assert_not_called()
        self.assertEqual(publish.heads()[publish.REF], tip)
        self.assertEqual(publish.read(self.root/"github.json")["commits"][self.local], tip)

    def test_merge_main_while_preserving_shared_additions(self):
        self.run_publish()
        tip = publish.heads()[publish.REF]
        main = self.git("commit-tree", self.base+"^{tree}", "-p", self.base, data="upstream")
        self.git("push", "origin", main+":refs/heads/main")
        self.run_publish().assert_called_once()
        new = publish.heads()[publish.REF]
        self.assertTrue(publish.ancestor(tip, new))
        self.assertTrue(publish.ancestor(main, new))
        self.assertEqual(publish.heads()["refs/heads/main"], main)

    def test_failed_gate_and_race_do_not_push(self):
        with self.assertRaises(ValueError):
            self.run_publish(ValueError("failed gate"))
        self.assertNotIn(publish.REF, publish.heads())
        def race(*args):
            self.git("push", "origin", self.base+":"+publish.REF)
        with self.assertRaisesRegex(ValueError, "Remote changed"):
            self.run_publish(race)
        self.assertEqual(publish.heads()[publish.REF], self.base)

    def test_wrong_remote_and_extraneous_paths(self):
        self.assertFalse(publish.enabled())
        self.git("config", "--local", "spintires.publishVerified", "true")
        self.assertTrue(publish.enabled())
        with self.assertRaisesRegex(ValueError, "Unexpected origin"):
            publish.check_origin()
        with self.assertRaisesRegex(ValueError, "Unexpected change"):
            publish.check_tree(self.base, self.local)
