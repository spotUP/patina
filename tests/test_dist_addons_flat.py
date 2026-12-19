#!/usr/bin/env python3
"""Flat, the stand-alone flat-look package (PFP-4): its package row and its addon drawer.

Flat installs on a plain Workbench (needs-base "-": no UP-Term, so no vsh and no ENVARC:up-term in its scripts),
into one drawer assigned as Flat: (SYS:Flat by default). The up-patina window-manager kit moved to winner."""
import pathlib, re, sys, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import mkinstaller, pkgs

FLAT = ROOT / 'dist/addons/flat'


def read(p):
    return pathlib.Path(p).read_text(encoding='latin-1')



class FlatPackage(unittest.TestCase):
    def test_rows(self):
        rows = {r['id']: r for r in pkgs.rows()}
        flat = rows['flat']
        self.assertEqual((flat['archive'], flat['needs-base'], flat['record']), ('upkg-patina', '-', 'ENVARC:upkg/upkg-patina'))
        self.assertEqual(pkgs.table_depends().get('flat', []), [])

    def test_templates_resolve_and_stay_off_up_term(self):
        for name in ('install.dos', 'Install.installer'):
            text = mkinstaller.build(FLAT / name, 'flat')
            self.assertEqual(re.findall(r'@[A-Z0-9]+@', text), [], name)
        un = mkinstaller.build(ROOT / 'dist/common/uninstall-addon.dos', 'flat')
        self.assertIn('SSBLOCK DEL Flat S:Startup-Sequence', un)
        for name in ('install.dos', 'uninstall-body.dos'):
            text = read(FLAT / name)
            for w in ('vsh', 'ENVARC:up-term', 'UP-Term:', 'UPTREAL:'):
                self.assertIsNone(re.search(r'(?m)^[^;\n]*' + re.escape(w), text), '%s runs %s' % (name, w))

    def test_one_drawer_default_sys_flat(self):
        self.assertIn('DESTTEXT=SYS:Flat', read(ROOT / 'dist/values/flat.txt'))
        inst = mkinstaller.build(FLAT / 'Install.installer', 'flat')
        self.assertIn('(askdir', inst)
        self.assertIn('"SYS:Flat"', mkinstaller.build(FLAT / 'install.dos', 'flat'))
        dos = read(FLAT / 'install.dos')
        self.assertIn('Assign Flat: "$UPTOPTDEST"', dos)
        for w in ('Flat:Themes', 'Flat:Icons', 'lucide/lucide.dat lucide/outline.dat Flat:Icons'):
            self.assertIn(w, dos)

    def test_amigados_3x_can_run_the_scripts(self):
        # PFP-5-F1: Copy on 3.1 (40.1) and 3.2 (47.7) has no PAT keyword; the install stopped after the themes
        import re
        for f in sorted((ROOT / 'dist').rglob('*.dos')):
            for line in read(f).splitlines():
                if line.lstrip().startswith('Copy '):
                    self.assertNotRegex(line, r'\bPAT\b', f'{f}: {line}')
        # PFP-5-F2: a ReadArgs key named SSBLOCK swallows the word SSBLOCK and shifts every argument
        tpl = re.search(r'ReadArgs\(\(STRPTR\)"([^"]*)"[^;]*;\s*\n\s*if \(!rda\) \{\s*\n\s*PutStr\(\(STRPTR\)"patina-flat SSBLOCK',
                        read(ROOT / 'patina/flat.c'))
        self.assertIsNotNone(tpl)
        self.assertNotIn('SSBLOCK', tpl.group(1).upper().split(',')[0])

    def test_boot_blocks_and_hand_over(self):
        dos = read(FLAT / 'install.dos')
        add = dos.index('SSBLOCK ADD Flat IPrefs')
        self.assertIn('Flat:patina-flat BOOT', dos[add:add + 200])
        self.assertIn('Flat:patina-flat PENS', dos)
        # the up-patina 1.2 blocks go before Flat's are added (two patina-flat starts would race)
        self.assertLess(dos.index('SSBLOCK DEL Patina-Flat S:Startup-Sequence'), add)
        self.assertLess(dos.index('SSBLOCK DEL Patina-Pens S:User-Startup'), add)

    def test_no_return_code_check_after_a_line_that_resets_the_code(self):
        # EndIf, Else and Lab set the return code to 0, so an If WARN right after one never sees the command's answer
        bad, checks = [], 0
        for p in sorted((ROOT / 'dist').rglob('*.dos')):
            prev = ''
            for line in (l.strip() for l in read(p).splitlines()):
                if not line or line.startswith(';'):
                    continue
                if re.match(r'(?i)if\s+(not\s+)?(warn|error|fail)\b', line):
                    checks += 1
                    if re.match(r'(?i)(endif|else|lab)\b', prev):
                        bad.append('%s: %s after %s' % (p.relative_to(ROOT), line, prev))
                prev = line
        self.assertGreater(checks, 10, 'parser found no checks')
        self.assertEqual(bad, [])


if __name__ == '__main__':
    unittest.main()
