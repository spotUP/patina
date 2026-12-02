"""patina-menu's link follows UPTERM_PORTS (ported from vtcon tests/test_dist_ports_path.py).

2026-10-27: `UPTERM_PORTS=<worktree> make dist` stopped with "No rule to make target
.../upterm-ports/build/sysroot/UP-Term/lib/libupkgui.a, needed by build/amiga/patina-menu": a ports
build in a worktree was ignored for the library and the compiler. Checked through make itself: with
UPTERM_PORTS pointing at a temporary tree that has the libraries and the compiler, a dry run of
patina-menu names that tree, and the main checkout never. libupkgui is archived out of that tree at
the pinned commit (tools/upkgui.rev) and linked from build/upkgui/<rev>.
"""
import os, pathlib, subprocess, tempfile, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class PortsPath(unittest.TestCase):
    def test_patina_menu_uses_upterm_ports(self):
        with tempfile.TemporaryDirectory() as tmp:
            ports = pathlib.Path(tmp) / 'ports-worktree'
            lib = ports / 'build/sysroot/UP-Term/lib'
            lib.mkdir(parents=True)
            for name in ('libupkgui.a', 'libncursesw.a', 'libixcompat.a'):
                (lib / name).write_bytes(b'')
            (ports / 'tools').mkdir()
            (ports / 'tools/m68k-cc').write_text('#!/bin/sh\n')
            # the stamp rule runs `$(MAKE) -C <home>/src upkg-ui` even under -n: give it a stub tree
            home = pathlib.Path(tmp) / 'upkgui-home'
            (home / 'src').mkdir(parents=True)
            (home / 'src/Makefile').write_text('upkg-ui:\n')
            env = dict(os.environ)
            env.pop('UPKGUI_SYS', None)
            r = subprocess.run(['make', '-n', '-B', '-C', str(ROOT), 'build/amiga/patina-menu',
                                'UPTERM_PORTS=%s' % ports, 'UPKGUI_HOME=%s' % home], capture_output=True, text=True, env=env)
            out = r.stdout + r.stderr
            self.assertNotIn('No rule to make target', out)
            self.assertIn('%s/tools/m68k-cc' % ports, out)
            self.assertIn('git -C %s archive' % ports, out)
            self.assertIn('%s/src/build/sysroot/UP-Term/lib/libupkgui.a' % home, out)
            main_ports = str(ROOT.parent / 'upterm-ports') + '/'
            for line in out.splitlines():
                if 'm68k-cc' in line and 'patina-menu' in line:
                    self.assertNotIn(main_ports, line)


if __name__ == '__main__':
    unittest.main()
