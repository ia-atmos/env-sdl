# The environment is `env.atm` (with `env.cfg`), which a program takes
# with the compiler of ia-atmos/lang:
#
#   /path/to/lang/atmos --env=/path/to/env-sdl/ game.atm
#
#   make tests ATMOS=/path/to/lang      runs tst/run.sh
#
# `make ATMOS=/path/to/lang` still builds `atmos-sdl`, the dedicated
# compiler, until lang removes `make env`:
#
# ATMOS is a checkout of https://github.com/ia-atmos/lang, already built
# (`make -C /path/to/lang`). The result is the executable `./atmos-sdl`,
# which compiles and runs a program with `env.atm` included and the SDL
# libraries linked:
#
#   cd exs/rocks/ && ../../atmos-sdl main.atm
#
# It keeps depending on that checkout (the runtime), on a C compiler, and
# on the development packages of SDL2, SDL2_image, SDL2_ttf, and
# SDL2_mixer.

ATMOS ?= ../lang
HERE  := $(abspath .)
LIBS  := -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

.PHONY: all tests clean

all: atmos-sdl

# rebuilt when the environment or the compiler changes
atmos-sdl: env.atm $(wildcard $(ATMOS)/atmos)
	@test -x "$(ATMOS)/atmos" || \
	    { echo "make : compiler not found : $(ATMOS)/atmos (set ATMOS=/path/to/lang)"; exit 1; }
	$(MAKE) -C "$(abspath $(ATMOS))" env \
	    OUT="$(HERE)/atmos-sdl" \
	    ENV="$(HERE)/env.atm" \
	    ENV_LDFLAGS="$(LIBS)"

tests:
	ATMOS="$(abspath $(ATMOS))" tst/run.sh

clean:
	rm -f atmos-sdl
	rm -rf tst/out
