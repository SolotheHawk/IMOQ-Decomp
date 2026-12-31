# .hack//Infection matching decompilation
#
#   make                build every unit in src/ and the C tools
#   make tools          build the C tools only
#   make build/obj/source/area01.o
#   make build/parked/source/area01.o   the same with its parked (NON_MATCHING) bodies
#   make GAME=mutation  the same source built for another game of the series, into build/mutation/obj (tools/scripts/port)
#
# Units mirror the original tree: src/source/*.cpp, src/system/*.cpp.
# Unfinished functions live under #ifdef NON_MATCHING and are not built by default.

# the game: none is Infection, whose objects go to build/obj; another's go to build/<game>/obj, with GAME defined as its
# volume. Source that differs says `#if GAME >= 2`; without the define GAME counts as 0, which is Infection
VOLUME   := $(or $(if $(GAME),$(patsubst %:$(GAME),%,$(filter %:$(GAME),2:mutation 3:outbreak 4:quarantine))),)
$(if $(GAME),$(if $(VOLUME),,$(error GAME is mutation, outbreak or quarantine)))
OUT      := build$(if $(GAME),/$(GAME))

# Infection and Mutation were built by 3.0.1 (020123), Outbreak and Quarantine by 3.0b38 (030307)
LATER    := $(filter 3 4,$(VOLUME))
CC_DIR   := compilers/$(if $(LATER),mwcps2-3.0b38-030307,mwcps2-3.0.1-020123)
WIBO     := tools/bin/wibo
# the compiler with its uninitialized float-constant byte set from config/uninit/<unit>.tsv (tools/src/mwpatch.c)
MWCC_EXE := $(if $(LATER),$(CC_DIR)/mwccps2.exe,build/mwcc/mwccps2.exe)
# the same compiler with a0 and a1 already recorded as its runtime helpers' argument registers, for the units
# config/helper-regs.tsv lists (tools/src/mwpatch.c, -m)
HELPER_EXE   := $(if $(LATER),$(MWCC_EXE),build/mwcc/mwccps2-a0a1.exe)
# (a file compiled inside another one counts for the file that includes it)
HELPER_UNITS := $(shell awk -F'\t' 'FNR == NR { h[$$1] = $$2; next } NF > 1 && $$1 ~ /\// { print ($$1 in h) ? h[$$1] : $$1 }' config/groups.tsv config/helper-regs.tsv | sort -u)
mwcc_for = $(WIBO) $(if $(filter $(1),$(HELPER_UNITS)),$(HELPER_EXE),$(MWCC_EXE))
CC_DEPS  := $(MWCC_EXE) $(HELPER_EXE) config/helper-regs.tsv
UNINIT   := $(shell find config/uninit -name '*.tsv' 2>/dev/null | sort)
# EXTRA (extra compiler flags for a trial build) is part of every object's inputs: a change rebuilds them, so an
# object built with other flags is never reused
EXTRA_STAMP := $(OUT)/extra-flags
$(shell mkdir -p $(OUT); printf '%s\n' '$(EXTRA)' | cmp -s - $(EXTRA_STAMP) || printf '%s\n' '$(EXTRA)' > $(EXTRA_STAMP))
CFLAGS   := -c -g -lang c++ -Cpp_exceptions off -RTTI off -str readonly -gccinc -Iinclude$(if $(VOLUME), -DGAME=$(VOLUME))
# the engine headers, precompiled at the game's -O2,p and put before every C++ unit: the compiler keeps the settings an
# inline body was parsed with, so retail's merged copies of these headers' functions are unscheduled in the -O4,p units too
# and have no debug or line records (include/system/engine.pch). -include looks for it from the include directory
PCH      := $(if $(GAME),$(OUT)/engine.mch,build/mwcc/engine.mch)
# per-unit optimization flags: config/flags.tsv (unit, flags, evidence); -O2 if the unit isn't listed
unitflags = $(or $(shell awk -F'\t' -v u='$(1)' '$$1==u{print $$2; exit}' config/flags.tsv),-O2)
export MWCIncludes := include

HOSTCC   := gcc
HOSTFLAGS:= -O2 -Wall -Wextra -Wno-format-truncation

# files compiled inside another one (config/groups.tsv) have no object: one left by an earlier build is removed, as the
# checks read every object under build/obj
MEMBERS  := $(shell awk -F'\t' 'NF == 2 && $$1 ~ /\// { print $$1 }' config/groups.tsv)
STALE    := $(wildcard $(foreach m,$(basename $(MEMBERS)),$(OUT)/obj/$(m).o $(OUT)/parked/$(m).o))
# so is the parked object of a unit that parks nothing any more: it would show functions as open that match
STALE    += $(shell { grep -rl '^.ifdef NON_MATCHING' src | sed 's/^src/parks &/'; find build/parked -name '*.o' 2>/dev/null; } | \
              awk 'FNR == NR { if (NF == 2 && $$1 ~ "/") host[$$1] = $$2; next } \
                $$1 == "parks" { u = substr($$2, 5); if (u in host) u = host[u]; sub(/\.[A-Za-z]*$$/, "", u); keep["build/parked/" u ".o"]; next } \
                !($$1 in keep)' config/groups.tsv -)
$(if $(strip $(STALE)),$(shell rm -f $(STALE)))
SRCS     := $(filter-out $(addprefix src/,$(MEMBERS)),$(shell find src -name '*.cpp' 2>/dev/null))
# a unit the original tree names with an upper-case extension (source/sndSYS.CPP) keeps it
SRCS     += $(shell find src -name '*.CPP' -o -name '*.c' 2>/dev/null)
OBJS     := $(patsubst src/%,$(OUT)/obj/%.o,$(basename $(SRCS)))
TOOLS    := $(patsubst tools/src/%.c,tools/build/%,$(wildcard tools/src/*.c))

.PHONY: all tools clean
all: tools $(OBJS)
tools: $(TOOLS)

# the patches are for 3.0.1 alone: the later compiler runs as it is, and it has no -include: the units' own includes give it
# the engine headers as text
ifeq ($(LATER),)
# the table directories too: a table added or removed changes them
$(MWCC_EXE): $(CC_DIR)/mwccps2.exe $(UNINIT) $(shell find config/uninit -type d 2>/dev/null) tools/build/mwpatch
	@mkdir -p $(dir $@)
	cp $(CC_DIR)/LMGR326B.dll $(dir $@)
	tools/build/mwpatch $< $@ $(UNINIT)

$(HELPER_EXE): $(MWCC_EXE)
	tools/build/mwpatch -m 0x30 $(CC_DIR)/mwccps2.exe $@ $(UNINIT)
endif

HEADERS := $(shell find include -name '*.h' 2>/dev/null)

$(PCH): include/system/engine.pch $(HEADERS) $(MWCC_EXE)
	$(WIBO) $(MWCC_EXE) $(CFLAGS) -O2,p -precompile $@ $<

# one unit's two objects, by the extension the original tree gives it: build/obj/, and build/parked/ with the parked
# (NON_MATCHING) bodies compiled in, kept apart so a check of unfinished work never leaves a stale default object
# behind (`match -n`)
# $(1) directory, $(2) its source tree, $(3) extension, $(4) language, $(5) extra define
define unit_rule
$(OUT)/$(1)/%.o: $(2)/%.$(3) $$(if $$(LATER),,$$(PCH)) config/flags.tsv $$(CC_DEPS) $$(EXTRA_STAMP) $$(HEADERS)
	@mkdir -p $$(dir $$@)
	@rm -f $$@
	$$(call mwcc_for,$$*.$(3)) $$(subst -lang c++,-lang $(4),$$(CFLAGS))$(if $(filter c++,$(4)),$(if $(LATER),, -include ../$(PCH))) $$(call unitflags,$$*.$(3))$(5) $$(EXTRA) $$< -o $$@
endef
# mwUtils_PS2.c is the one C unit: its symbols are unmangled
lang_of = $(if $(filter c,$(1)),c,c++)
$(foreach e,cpp CPP c,$(eval $(call unit_rule,obj,src,$(e),$(call lang_of,$(e)))))
$(foreach e,cpp CPP c,$(eval $(call unit_rule,parked,build/parked/src,$(e),$(call lang_of,$(e)), -DNON_MATCHING)))

# a file that includes others is rebuilt when they change
define group_dep
$(OUT)/obj/$(basename $(2)).o: src/$(1)
$(OUT)/parked/$(basename $(2)).o: build/parked/src/$(1)
endef
$(foreach m,$(MEMBERS),$(eval $(call group_dep,$(m),$(shell awk -F'\t' -v m=$(m) '$$1 == m { print $$2 }' config/groups.tsv))))

# the parked build's source: bodies nobody has written yet left out (tools/scripts/written)
build/parked/src/%: src/% tools/scripts/written
	@mkdir -p $(dir $@)
	@tools/scripts/written $< > $@
.PRECIOUS: build/parked/src/% $(addprefix build/parked/src/,$(MEMBERS))

tools/build/variants tools/build/declspec: tools/src/extent.h
# these include dwarf1.c as a library
tools/build/globals tools/build/headergen tools/build/vptr tools/build/dump: tools/src/dwarf1.c

tools/build/%: tools/src/%.c
	@mkdir -p tools/build
	$(HOSTCC) $(HOSTFLAGS) $(if $(filter %/dwarf1.c,$(filter-out $<,$^)),-Wno-unused-function) -o $@ $<

clean:
	rm -rf build/obj build/gate
