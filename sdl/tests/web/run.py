#!/usr/bin/env python3
"""Opens the page of the test in a browser that nobody sees, and prints what the program said.
The browser is the first argument: python3 run.py google-chrome"""

import functools
import http.server
import pathlib
import subprocess
import sys
import tempfile
import threading

PAGE = pathlib.Path(__file__).resolve().parent / "build" / "web" / "O0"
FLAGS = ["--headless", "--no-sandbox", "--no-first-run", "--window-size=800,600", "--autoplay-policy=no-user-gesture-required"]
hasEnded = threading.Event()
said = []


class Server(http.server.SimpleHTTPRequestHandler):
    def do_POST(self) -> None:
        # source/page.js sends this at the end of the program.
        said.append(self.rfile.read(int(self.headers["Content-Length"])).decode())
        self.send_response(204)
        self.end_headers()
        hasEnded.set()

    def log_message(self, *values) -> None:
        pass


server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), functools.partial(Server, directory=str(PAGE)))
threading.Thread(target=server.serve_forever, daemon=True).start()
with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as profile:
    address = f"http://127.0.0.1:{server.server_port}/sdlWeb.html"
    browser = subprocess.Popen([sys.argv[1], *FLAGS, f"--user-data-dir={profile}", address], stderr=subprocess.DEVNULL)
    hasEnded.wait(60)
    browser.terminate()
    browser.wait()
print("".join(said) or "the program did not end")
sys.exit(0 if "everything works" in "".join(said) else 1)
