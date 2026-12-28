# The "Rocks!" game

A spaceship shooter game for 2 simultaneous players, ported from
[atmos-lang/sdl-rocks](https://github.com/atmos-lang/sdl-rocks) (v0.5).

- Hit the other ship.
- Avoid the rocks!
- Controls:
    - Left Ship: `WASD` to move, `Shift Left` to shoot.
    - Right Ship: Arrow keys to move, `Shift Right` to shoot.
    - `Enter` starts a battle, and `P` pauses it.

# Run

It requires the development files of SDL2, SDL2_image, SDL2_ttf, and
SDL2_mixer:

```
sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

```
cd exs/rocks
atmos main
```

# Files

- `main.atm`: the program, which runs the game with the seed of its
  argument.
- `game.atm`: the game as a task: window, background, points, and the
  main loop.
- `battle.atm`: a battle, with the ships and the pools of shots and
  meteors.
- `collisions.atm`: the task that emits the collisions of two sides.
- `ts.atm`: the tasks for ships, shots, and meteors.
- `base.atm`: what the others share: the size, two helpers, the font,
  and the sounds.
- `test-pause.atm`: a test of the pause, which also runs `game.atm`.
- `test-collisions.atm`: a test of `collisions.atm`.

`game.atm` and `collisions.atm` are tasks: `val Game = import task
"game.atm"`, then `await Game(seed)`. The others but `main.atm` and the
tests are modules: `val ts = import "ts.atm"`, then `ts.Ship`.
- `../../env.atm`: the SDL environment.

The images and sounds have their own authors: see `imgs/CREDITS` and
`snds/CREDITS`.

# Differences from the original

- `import` with the value of the module, as `require`, and functions of the environment instead of
  the methods of the Lua bindings: `sdl.part(tex, sx,sy,sw,sh, x,y)` for
  `REN::copy(tex, crop, rect)`.
- The events have their own tags: `:key.dn [key=:Enter]` for
  `:sdl [type=SDL.event.KeyDown, name='Return']`.
- Textures are pinned to their tasks, which releases them when the task
  ends.

# Test with no screen

```
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
SDL_ATM_FRAMES=320:16 \
SDL_ATM_KEYS="5:dn:Enter,20:dn:Shift.Left,21:up:Shift.Left" \
SDL_ATM_SHOT="100:/tmp/battle.png,310:/tmp/score.png" \
atmos main
```

It runs 320 frames of 16ms, starts a battle, shoots once from the left
ship, and saves the screen at frames 100 and 310. The shot hits the
other ship, so the last image shows the points as 1 and 0.

The test of the repository, `tst/run.sh rocks`, runs it this way, with
the seed 1 as its argument (see the header of `main.atm`).
