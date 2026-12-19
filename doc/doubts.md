# Doubts of the general review (2026-12-19)

The review of env-sdl asked by the author in the session `atmos`
(2026-12-19): migrate to lang 6842f5be, review against PORTS.md section 0,
then the idioms. Each doubt was decided on the conservative side, to be
read by the author at the end.

## 1. The type tests of a tag in the C of env.atm (step 1)

- What: MIGRATE.md section 7 makes a goto tag a subtype of `A_TAG`
  (`A_TAG_GOTO`). The checks `v.type == A_TAG` in `env.atm` (an option,
  a key name, a flip, a blend) compare the whole type.
- Options: (a) keep `== A_TAG`; (b) compare `A_TYPE5`, accepting goto tags.
- Chosen: (a).
- Why: a goto tag (`::x::`) is not a name of a key or an option; it is
  refused with the same message as any other wrong value.

## 2. The frame of a sprite in rocks (`exs/rocks/ts.atm`)

- What: `Ship` keeps `var frame` (the image of the key held, back to 0
  at its release, in a `defer`), and `Meteor` keeps `var dx` (the image
  from the distance moved). PORTS.md section 2 lists "current frame" as
  sprite state.
- Options: (a) keep them; (b) make each drawing a task that awaits the
  key and draws its own image.
- Chosen: (a), as env-pico (its doubts.md, 1).
- Why: no `if` or `match` reads them to decide what runs next; they only
  choose the image to draw. `var key`, which a `match` read, went
  (`doc/rocks-labels.md`).

## 3. Changes of behavior in rocks

- What: following env-pico, two move keys held add their accelerations
  (before, any release stopped the ship); a ship no longer fires while it
  explodes; two shots of one ship do not collide; a tie gives no point.
- Chosen: kept the new behavior; the screenshots of the tests are
  identical.
- Why: they follow from the structure (one task per key, the tag of a
  task as its kind) and match the author's own rocks.

## 4. Counters of frames in the tests (`tst/fixed.atm`, `frames.atm`, `keys.atm`, `time.atm`)

- What: `var n`, `var frame`, `var frames` count `:frame` or `:draw`.
- Options: (a) keep; (b) read `sdl.frame()`.
- Chosen: (a); only the `if ... { break }` of `time.atm` became an
  `until`.
- Why: they measure what the environment emits, independently of
  `sdl.frame()`, which some of these tests check; they decide nothing but
  the end of the loop that changes them.

## 5. The state in the C of the environment (`env.atm`, prelude)

- What: PORTS.md section 2 counts a C variable of a prelude as a state
  variable. Flags there: `SDL_F.on` (the first frame has started),
  `SDL_F.done` (the program ends), `SDL_SND_TRIED` (the audio was opened
  once), `SDL_KNAMES_OK` (the table of key names is valid), `SDL_TEST`
  and `SDL_TESTING` (the test modes).
- Options: (a) keep them; (b) move the frame loop to Atmos tasks.
- Chosen: (a).
- Why: they live on the native side of the border, under the protocol of
  the runtime (`sleep`, `step.pre` that returns whether the program ends,
  `finalize`), which calls functions and owns no task of the environment.
  `SDL_F.done` is the value the protocol asks of `step`; the others are
  lazy initializations and caches of SDL. The Atmos side of `env.atm` is
  the table `sdl` of functions, with no task and no state variable.

## 6. The random draws of a meteor (IDIOMS `spawner-draws-random`)

- What: `Meteor` draws its position and its speed itself; the idiom
  draws them at the spawn and passes them.
- Options: (a) keep; (b) draw them in `Battle` and pass a table.
- Chosen: (a).
- Why: SHOULD; the speeds depend on the screen, known in `ts.atm`, and
  moving the draws risks their order under a fixed seed (the screenshots).

## 7. The ships' table of rocks is not frozen (IDIOMS `pin-smallest-scope`)

- What: `pin V = &[...]` in `battle.atm` raises "invalid constant :
  mutable table at @pos": `base.PP(...)` returns a table.
- Chosen: `pin V = [...]`, not frozen; `SHIP_VEL_MAX` and `SHOT_DIM` are
  `pin X = &[...]`.
- Why: the positions are computed once; making `PP` return a frozen
  table would change a helper shared with the drawing of texts.

## 8. The pause of rocks and the releases (IDIOMS `mute-lets-close`)

- What: `mute b(true)` does not name `<!:key.up>`.
- Chosen: kept, as env-pico's current rocks: the keys of a ship start
  again at `:mute [true]` (their `defer` releases them), so a release
  during the pause is not needed.
