"""patina-gui loses no typed key while a window resize is pending (source guard).

key() and super_key() return without acting while g->await is set, so event_loop must not take a key out of the port
then: it reads the port only through msg_next, which leaves the keys queued until IDCMP_CHANGEWINDOW.
"""
import pathlib, re, unittest

GUI = pathlib.Path(__file__).resolve().parent.parent / "patina" / "gui.c"


class GuiAwaitKeys(unittest.TestCase):
    def test_event_loop_leaves_keys_in_the_port(self):
        src = GUI.read_text(errors="replace")
        loop = re.search(r"^static void event_loop\(gui \*g\)\n\{(.*?)^\}", src, re.S | re.M).group(1)
        self.assertNotIn("GetMsg(", loop, "event_loop takes messages past msg_next: keys are lost during a resize")
        self.assertIn("msg_next(g, 0) ? SetSignal", loop, "event_loop sleeps on keys that are already in the port")
        nxt = re.search(r"^static struct IntuiMessage \*msg_next\(.*?^\}", src, re.S | re.M).group(0)
        self.assertRegex(nxt, r"!g->await \|\| \(cls != IDCMP_VANILLAKEY && cls != IDCMP_RAWKEY\)")


if __name__ == "__main__":
    unittest.main()
