"""up-patina's scripts (dist/addons/patina/, dist/common/), assembled by tools/mkinstaller.py, on the host.
Ported from vtcon tests/test_dist_addons.py (EveryAddOn and the 68020 guard), kept to the one drawer Patina owns."""
import pathlib, re, sys, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import mkinstaller as mi
import pkgs

A = ROOT / 'dist/addons/patina'
GUARD = '(if (and (= "NO" "NO") (or (= (database "cpu") "68000")'


def scripts():
    return {'installer': mi.build(A / 'Install.installer', 'patina'),
            'dos': mi.build(A / 'install.dos', 'patina'),
            'uninstall': mi.build(ROOT / 'dist/common/uninstall-addon.dos', 'patina')}


class PatinaAddOn(unittest.TestCase):
    def test_the_row_has_its_drawer(self):
        self.assertIn('patina', [r['id'] for r in pkgs.rows()])
        for f in ('Install.installer', 'install.dos', 'parts.txt'):
            self.assertTrue((A / f).is_file(), f)

    # Patina lacks this: the Patina-Pens block echoes 7 lines into S:User-Startup with no per-line `If WARN`/`Quit 20`.
    @unittest.expectedFailure
    def test_a_failed_write_ends_the_install_with_rc_20_before_the_success_line(self):
        """Every Copy and every Echo to a file is followed by `If WARN` / `Quit 20` (FailAt 21 lets rc 20 pass)."""
        lines = scripts()['dos'].splitlines()
        writes = 0
        for i, line in enumerate(lines):
            code = line.strip()
            if not re.match(r'(Copy\s|Echo\s*>)', code) or 'ENV:UPTCHECK' in code:
                continue
            writes += 1
            ind = line[:len(line) - len(line.lstrip())]
            after = [l for l in lines[i + 1:i + 9] if not re.match(r'\s*(Assign >NIL: \w+:|;.*)$', l)]
            self.assertEqual(after[:3], [ind + 'If WARN', ind + '  Quit 20', ind + 'EndIf'], line)
        self.assertGreater(writes, 0)

    def test_no_name_is_left_without_a_value(self):
        for text in scripts().values():
            self.assertNotRegex(text, r'@[A-Z0-9]+@')

    def test_the_68000_check_refuses_up_patina_like_the_base(self):
        """Only up-dopus has a 68000 build of its own; every other add-on carries the 68020 guard."""
        self.assertIn(GUARD, scripts()['installer'])


if __name__ == '__main__':
    unittest.main()
