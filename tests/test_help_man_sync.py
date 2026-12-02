"""The GETTING STARTED section of man/patina.1 is exactly what tools/gen_patina_help.py makes from
dist/patina.help, and the generated amhelp.inc carries both sections. A hand edit of either side fails
(ported from vtcon tests/test_help_man_sync.py)."""
import pathlib, subprocess, sys, tempfile, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
GEN = ROOT / 'tools/gen_patina_help.py'
HELP, MAN, KMAP = ROOT / 'dist/patina.help', ROOT / 'man/patina.1', ROOT / 'upcore/dist/keymap'


class HelpManSync(unittest.TestCase):
    def test_man_page_matches_the_help_text(self):
        r = subprocess.run([sys.executable, '-I', str(GEN), '--check', str(HELP), str(KMAP), str(MAN)],
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_amhelp_inc_has_both_sections_with_placeholders(self):
        with tempfile.TemporaryDirectory() as d:
            inc = pathlib.Path(d) / 'amhelp.inc'
            subprocess.run([sys.executable, '-I', str(GEN), str(HELP), str(KMAP), str(inc)], check=True)
            text = inc.read_text()
        for name in ('amhelp_welcome', 'amhelp_help'):
            self.assertIn('static const char %s[]' % name, text)
        self.assertIn('{key:menu:root}', text)


if __name__ == '__main__':
    unittest.main()
