# env-sdl

An [SDL2][sdl] environment for [Atmos][atmos]: the window, the input, the
images, the text, the sound, and the time, with a test mode with no screen.

- [`env.atm`](env.atm): the environment, with its functions in the
  table `sdl`, and [`env.cfg`](env.cfg): what its build needs.
- [`doc/api.md`](doc/api.md): the reference.
- [`tst/`](tst/): the tests (`tst/run.sh`).
- [`exs/rocks/`](exs/rocks/): a spaceship shooter for 2 players.
- [`doc/`](doc/): the documents of the design, and
  [`doc/learned.md`](doc/learned.md): what the moves of the three games taught.

[sdl]:   https://www.libsdl.org/
[atmos]: https://github.com/ia-atmos/lang

# Run

```
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
git clone https://github.com/ia-atmos/lang     # branch pin-pool 9263598b
make -C lang
cd exs/rocks/
../../lang/atmos main
```

The compiler takes the environment from its directory, named in the
`main.cfg` beside the program (`[env=["../../"]]`): its `env.atm` before
the program, and the libraries that `env.cfg` names. A program is only
its own code.

```
sdl.window &[title="Hello", width=320, height=240]
spawn {
    loop on :draw {
        sdl.fill(0xFF0000FF, 110, 70, 100, 100)
    }
}
await :key.dn
```

A game gets the environment as a checkout of this repository at a fixed
commit, names it in the `.cfg` of its main file, and builds with
`atmos main` (see
[`doc/api.md`](doc/api.md)).

# Tests

```
tst/run.sh [name ...]               # ATMOS=/path/to/lang, default ../lang
tst/run.sh --asan                   # with the address sanitizer
```

The tests run with no screen (`SDL_VIDEODRIVER=dummy`), with a fixed
number of frames and scripted input, and compare their traces and their
screenshots, pixel by pixel. The test mode is in
[`doc/api.md`](doc/api.md#the-test-mode).

Under `--test` (`test` blocks), the runtime runs no loop: the time and
the input come only from the test (`sdl.test.frame()` runs a frame). To
run a program for real without a window (an export, CI), run it
normally with `SDL_VIDEODRIVER=dummy`, as pico-slides does for its PDF
export.

# Status

The environment of the three games ported over SDL2 (Pingus, SNKRX,
Flare), which moved over it with their tests identical, and of
SuperTux. It started as `lib/sdl.atm` of the compiler.
The plan and what is pending are in [`.claude/plans/`](.claude/plans/).
