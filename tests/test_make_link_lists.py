"""Link lists carry the provider of every symbol patina/leaf_core.c needs (ported from vtcon).

leaf_core.c calls gte_dirty, gte_row and gte_row_label, defined in render/gthemes_core.c. A link line
naming leaf_core.c without it fails with "undefined symbol _gte_dirty". This expands the real link
recipes with `make -n -B` (nothing compiled) and checks that every link line naming the user also
names the provider exactly once.
"""
import pathlib, re, subprocess, tempfile, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
TARGETS = ["build/amiga/" + t for t in ("Patina", "patina-menu", "patina-gui", "jobprobe")]
USER, PROVIDER = "patina/leaf_core.c", "render/gthemes_core.c"
MIN_LINES = 4


def names(word, path):
    return word == path or word.endswith("/" + path)


class LinkLists(unittest.TestCase):
    def test_every_leaf_core_link_names_gthemes_core_once(self):
        with tempfile.TemporaryDirectory() as sys:
            # a ready libupkgui tree, so the dry run reaches the patina-menu link line instead of the archive step
            (pathlib.Path(sys) / 'lib').mkdir()
            for lib in ('libupkgui.a', 'libncursesw.a', 'libixcompat.a'):
                (pathlib.Path(sys) / 'lib' / lib).write_bytes(b'')
            out = subprocess.run(["make", "-n", "-B"] + TARGETS + ["UPKGUI_SYS=" + sys], cwd=ROOT,
                                 capture_output=True, text=True).stdout
        lines = []
        for ln in out.splitlines():
            m = re.search(r" -o (\S+)", ln)
            if m and ".c" in ln and not re.search(r" -c ", ln):
                lines.append((m.group(1), ln.split()))
        users = [(t, w) for t, w in lines if any(names(x, USER) for x in w)]
        self.assertGreaterEqual(len(users), MIN_LINES, "parser found too few link lines")
        for target, words in users:
            self.assertEqual(sum(names(x, PROVIDER) for x in words), 1, target)


if __name__ == '__main__':
    unittest.main()
