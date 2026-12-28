# rocks: the keys of a ship and the end of a battle

From the general review of 2026-12-19 (lang PORTS.md, section 0). Rule 3A
is suspended for this review: the tables and the skeletons are written
here and the code follows; the author reads them at the end. The model is
`exs/rocks` of env-pico, the author's own code.

## 1. The keys of a ship (`exs/rocks/ts.atm`, `Ship`)

### Before

`Ship` kept `var key`, the last key pressed:

- set by every `:key.dn` (a move key, the shot key, or any other key);
- set to `nil` by every `:key.up`, which also zeroed the acceleration;
- read by a `match` at each `:draw` to choose the image of the ship.

The shots were fired by the same loop, which outlived the ship's
`watching :collided` (a ship could fire while it exploded).

### Transitions (one per move key `k`: l, r, u, d)

| From          | Event              | To            | Effect                          |
|---------------|--------------------|---------------|---------------------------------|
| released      | `:key.dn` of `k`   | held          | `frame` of `k`, `acc += k`      |
| held          | `:key.up` of `k`   | released      | `frame = 0`, `acc -= k` (defer) |
| held          | `:mute [true]`     | released      | the same (the keys start again) |
| released/held | another key        | (ignored)     |                                 |

The shot key is a loop of its own, inside `watching :collided`.

### Skeleton

```
task Ship (V, shots) {
    ...
    var frame = 0                       ;; the image of the key held (data)
    val task Key (k, ax, ay) {
        loop {
            await :key.dn &[key=V.ctl.move[k]]
            ...                         ;; frame, acc
            defer { ... }               ;; frame = 0, acc back
            await :key.up &[key=V.ctl.move[k]]
        }
    }
    spawn {
        loop {
            spawn Key(:l, ...) ; ... ; spawn Key(:d, ...)
            await :mute &[true]          ;; a release is not seen while muted
        }
    }
    watching :collided {
        par { loop on :key.dn &[key=V.ctl.shot] { spawn @shots Shot(...) } }
        with { loop on :draw { ... frame ... } }
        with { loop us on :clock { ... } }
    }
    watching 100ms { ... }              ;; the explosion
}
```

`var key` and its `match` go. `frame` stays as data (as in env-pico,
doubts.md 1 there): it only chooses the image drawn. Two keys held at once
now add their accelerations (the original zeroed both at any release).

## 2. The end of a battle (`exs/rocks/battle.atm`, `Battle`)

### Before

The ships lived in a pool; each kept `pub.tag` (`:L`, `:R`), the shots
`:l`, `:r`, the meteors `:M`. The collisions compared the pairs of tags
with a table of six cases. The battle took the tag of the first ship to
end (`watching :any ships`), and the ship returned its own tag.

### After

The kind of each task is the tag of the task (PORTS.md section 7): the
ships are spawned `:L` and `:R`, a shot takes the tag of its ship, the
meteors are `:M`. The collisions are declared by side (`collisions.atm`):
left against right, and both against the meteors.

| From      | Event                       | To                         |
|-----------|-----------------------------|----------------------------|
| battle    | a ship ends                 | winner: the other, or none |

### Skeleton

```
task Battle () {
    pin meteors = tasks()
    pin shots = [L=tasks(3), R=tasks(3)]
    pin ships = [L = spawn :L ts.Ship(...), R = spawn :R ts.Ship(...)]
    spawn { ... }                       ;; meteors, every period
    spawn Collisions(...)               ;; L against R
    spawn Collisions(...)               ;; L and R against the meteors
    await <ships.L || ships.R>
    val l, r = (ships.L ?? ::done::, ships.R ?? ::done::)
    ifs { l && r => nil ; l => :R ; r => :L }
}
```

Both ships may end in the same frame: then no one scores (the game adds
a point only `if winner`). Two shots of one ship no longer collide with
each other.
