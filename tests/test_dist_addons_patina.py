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

    def test_uninstall_removes_the_unconfirmed_apply_marker(self):
        """PFP-13: only Patina's start clears ENVARC:Patina/pending-revert(.d) (desk_dos_marker_recover); with Patina gone the
        uninstall must, file and drawer in one ALL Delete (C:Delete 40.x takes both), while bar.conf and themes stay."""
        text = scripts()['uninstall']
        line = next(l for l in text.splitlines() if 'pending-revert' in l and not l.lstrip().startswith(';'))
        self.assertRegex(line, r'^Delete >NIL: ENVARC:Patina/pending-revert ENVARC:Patina/pending-revert\.d ALL QUIET FORCE$')
        self.assertNotRegex(text, r'(?m)^[^;]*Delete[^\n]*ENVARC:Patina(/bar\.conf|/themes|/prefs)?(\s|$)')


if __name__ == '__main__':
    unittest.main()
