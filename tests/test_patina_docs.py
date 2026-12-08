#!/usr/bin/env python3
"""Patina documentation and add-on wiring: the lesson, the man page, the welcome text, the up-patina and Flat kit rows,
the wbstartup copy and the bar.conf install and uninstall rules. Reads only files in this repo."""
import pathlib, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


def read(p):
    return (ROOT / p).read_text(encoding='latin-1')


class PatinaDocs(unittest.TestCase):
    def test_welcome_lines_end_whole_sentences(self):
        # Owner 2026-11-03: the welcome window showed "... action. Press Escape" with no full stop, because a
        # sentence ran across a line break. Every welcome line is a whole sentence or a "label: key" row.
        text = (ROOT / 'dist/patina.help').read_text()
        welcome = text.split('[welcome]', 1)[1].split('\n[', 1)[0]
        for line in welcome.splitlines():
            line = line.rstrip()
            if not line or ':' in line:
                continue
            self.assertTrue(line.endswith('.'), 'welcome line is not a whole sentence: %r' % line)
        self.assertIn('Press Escape to close it.', welcome)

    def test_man_page_names_snap_focus_float_and_swap_keys(self):
        man = read('man/patina.1')
        for w in ('snaps the focused window', 'quarter', 'moves focus', 'swaps the focused tile', 'FLOAT TOGGLE'):
            self.assertIn(w, man)

    def test_directory_opus_section_in_lesson(self):
        les = read('dist/tutorial-lessons/14-patina-keys.lesson')
        for w in ('Directory Opus', 'upkg install dopus', 'Left Amiga + Shift + D'):
            self.assertIn(w, les)

    def test_lesson_and_man_page_exist(self):
        self.assertIn('Patina', read('dist/tutorial-lessons/14-patina-keys.lesson'))
        self.assertLessEqual(len('14-patina-keys.lesson'), 30)
        self.assertIn('.Nm Patina', read('man/patina.1'))

    def test_install_rows_and_startup_block(self):
        # the Patina programs are the up-patina add-on's `patina` part
        parts = read('dist/addons/patina/parts.txt')
        for f in ('Patina', 'patina-menu'):
            self.assertRegex(parts, r'(?m)^patina\s+Files/%s$' % f)
        self.assertRegex(read('dist/addons/flat/parts.txt'), r'(?m)^flat\s+Files/patina-gui$')  # PFP-4: moved to Flat
        self.assertIn('Copy Patina patina-menu patina-index amnotify AmTile UPTREAL:bin CLONE',
                      read('dist/addons/patina/install.dos'))
        self.assertIn('Copy wbstartup/Patina.info wbstartup/patina-index.info SYS:WBStartup CLONE', read('dist/addons/patina/install.dos'))

    def test_bar_conf_documented_and_installed_only_when_missing(self):
        man = read('man/patina.1')
        for w in ('super+b', 'ENVARC:Patina/bar.conf', 'clockalt', 'segment', 'Network emulated', 'No network',
                  'TOGGLE', 'PENS', '+N'):
            self.assertIn(w, man)
        self.assertRegex(read('dist/addons/patina/parts.txt'), r'(?m)^patina\s+Files/bar\.conf$')
        d = read('dist/addons/patina/install.dos')
        i = d.index('If NOT EXISTS ENVARC:Patina/bar.conf')
        self.assertIn('Copy bar.conf ENVARC:Patina/bar.conf CLONE', d[i:i + 120])
        u = read('dist/addons/patina/uninstall-body.dos')
        self.assertIn('ENVARC:Patina/bar.conf', u)
        self.assertNotRegex(u, r'(?m)^\s*Delete.*Patina/bar\.conf')

    def test_up_patina_readme_names_prerequisite_keys_bar_and_uninstall(self):
        r = read('dist/addons/patina/README.txt')
        for w in ('up-flat.lha', 'man patina', 'bar.conf', 'SYS:WBStartup', 'Uninstall'):
            self.assertIn(w, r)


if __name__ == '__main__':
    unittest.main()
