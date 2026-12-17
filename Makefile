# $(VERBOSE).SILENT:
#########################
# Project configuration #
#########################
#Sources directories
SRC_DIR=src
INC_DIR=include
MODS_DIR=modules
TEST_DIR=test
LD_DIR=ldscripts
TEMPLATE_DIR=templates
DEMOS_DIR=demos
SHADERS_DIR=shaders

DOCS_DIR=doc
LIB_DIR=lib

# Out directories
ELF_NAME=app
LIB_NAME=libmephisto

ADDITIONNAL_FILES = Makefile LICENSE README.md TODO.md .clang-format

CPREPROC = gcc -E # C preprocessor
CC = gcc # C compiler
CPPC = g++ # C++ compiler
SHC = glslc # Shader compiler
LINKER = ld # Linker

# Build directory
BUILD_ROOT = build

GLOBAL_INCLUDES = # a priori toujours vide

LINKER_SCRIPT_TEMPLATE=link.template.ld

# Extensions
EXT_TO_COMPILE = c cpp 
EXT_MODULES = cppm
EXT_INCLUDES = h hpp tpp
EXT_SHADERS = vert frag geom tesc 
EXT_OTHERS = json # tese comp glsl

# project specific libraries
LDLIBS = xcb xcb-sync xcb-xkb  vulkan

# project environnment variables, you can add any
export VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json
export ASAN_OPTIONS=detect_leaks=1:fast_unwind_on_malloc=0:malloc_context_size=40 

# C/C++ project flags
CFLAGS = 

CPPFLAGS = -std=c++26 -freflection -fmodules-ts 

##################
# Implementation #
##################

PROJECT_FILES = \
	$(INC_DIR)\
	$(SRC_DIR)\
	$(MODS_DIR)\
	$(TEST_DIR)\
	$(LD_DIR)\
	$(TEMPLATE_DIR)\
	$(DOCS_DIR)\
	$(DEMOS_DIR)\
	$(ADDITIONNAL_FILES)

OBJ_DIR := $(BUILD_ROOT)/obj
BIN_DIR := $(BUILD_ROOT)/bin
TESTS_BUILD = $(BUILD_ROOT)/$(TEST_DIR)

DEMOS_BUILD = $(BUILD_ROOT)/$(DEMOS_DIR)
DEMOS_OBJ_DIR = $(DEMOS_BUILD)/obj
DEMOS_BIN_DIR = $(DEMOS_BUILD)/bin

SHADERS_OBJ_DIR = $(BUILD_ROOT)/$(SHADERS_DIR)

LINKER_SCRIPT = $(BUILD_ROOT)/link.ld

PRECOMPILED_MACROS = -D__PROJECT_DIRECTORY__=\"$(shell pwd)\"


DEFAULT_FLAGS = -Wall -Wextra -Wconversion -Wno-unused-parameter -Wno-unused-function -Wno-sign-conversion -Wdouble-promotion
DEFAULT_FLAGS += -I$(INC_DIR) -I$(TEMPLATE_DIR) -I$(MODS_DIR) $(foreach i, $(GLOBAL_INCLUDES), -include $(i))
DEFAULT_FLAGS += $(PRECOMPILED_MACROS)
DEFAULT_LDLIBS = # Rien pour l'instant...

# Choix des drapeaux selon le mode de compilation :
ifeq ($(BUILD), release)
BUILD_MOD = RELEASE
DEFAULT_FLAGS += -DNDEBUG
DEFAULT_FLAGS += -O3
DEFAULT_FLAGS += -march=native # fast permet les optis mathématiques même si moins bien dans le cas général
else
BUILD_MOD = DEBUG
DEFAULT_FLAGS += -O0  -g3 -fsanitize=address,leak
LDFLAGS += -fsanitize=address,leak
endif

# Récupération des données nécessaires à la construction des binaires
ELF = $(BIN_DIR)/$(ELF_NAME)

INC = $(foreach e,$(EXT_INCLUDES),$(shell find ./$(INC_DIR)/ -name "*.$(e)")) \
	$(foreach e, $(EXT_INCLUDES), $(shell find ./$(TEMPLATE_DIR)/ -name "*.$(e)"))
INC := $(INC:./%=%)

SRC = $(foreach e,$(EXT_TO_COMPILE),$(shell find ./$(SRC_DIR)/ -name "*.$(e)"))
SRC := $(SRC:./%=%)

DEMOS_SRC = $(foreach e,$(EXT_TO_COMPILE), $(shell find ./$(DEMOS_DIR)/ -name "*.$(e)"))
DEMOS_SRC := $(DEMOS_SRC:./%=%)

OBJ = $(SRC) 
OBJ := $(OBJ:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJ := $(OBJ:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

MODS = $(foreach e,$(EXT_MODULES),$(shell find ./$(MODS_DIR)/ -name "*.$(e)"))
MODS := $(MODS:./%=%)

MODS_OBJ = $(MODS)
MODS_OBJ := $(MODS_OBJ:$(MODS_DIR)/%.cppm=$(OBJ_DIR)/%.interface.o)

SHADERS_SRC = $(foreach e,$(EXT_SHADERS),$(shell find ./$(SHADERS_DIR)/ -name "*.$(e)"))
SHADERS_SRC := $(SHADERS_SRC:./%=%)

SHADERS_OBJ = $(SHADERS_SRC)
SHADERS_OBJ := $(foreach e,$(EXT_SHADERS), $(SHADERS_OBJ:$(SHADERS_DIR)/%.$(e)=$(SHADERS_OBJ_DIR)/%.$(e).spv))


LIB = $(wildcard $(LIB_DIR)/*.a)

##### TESTS CONFIG #####
ifdef TFILES
TESTS = $(foreach t,$(TFILES),$(shell find ./$(TEST_DIR)/ -name "$(t)"))
else
TESTS = $(foreach e,$(EXT_TO_COMPILE),$(shell find ./$(TEST_DIR)/ -name "*.test.$(e)"))
endif
TESTS := $(TESTS:./%=%)

TESTS_SRC := $(TESTS)

TESTS := $(TESTS:$(TEST_DIR)/%.test.cpp=$(TESTS_BUILD)/%.cpp.exe)
TESTS := $(TESTS:$(TEST_DIR)/%.test.c=$(TESTS_BUILD)/%.c.exe)

TESTS_OBJ = $(filter-out %/main.o, $(OBJ))

##### DEMOS CONFIG #####
ifdef DEMO
DEMO_BIN = $(DEMOS_BIN_DIR)/$(DEMO)/main.exe

DEMO_SRC = $(foreach e,$(EXT_TO_COMPILE),$(shell find ./$(DEMOS_DIR)/$(DEMO)/ -name "*.$(e)"))
DEMO_SRC := $(DEMO_SRC:./%=%)

DEMO_OBJ = $(DEMO_SRC) 
DEMO_OBJ := $(DEMO_OBJ:$(DEMOS_DIR)/$(DEMO)/%.cpp=$(DEMOS_OBJ_DIR)/$(DEMO)/%.o)
DEMO_OBJ := $(DEMO_OBJ:$(DEMOS_DIR)/$(DEMO)/%.c=$(DEMOS_OBJ_DIR)/$(DEMO)/%.o)
endif

.phony: all
all: $(ELF) $(TESTS) $(SHADERS_OBJ) | $(TESTS_BUILD)

.phony: shaders
shaders: $(SHADERS_OBJ)

.phony: test
test: $(LINKER_SCRIPT) $(TESTS) | $(TESTS_BUILD)
	@echo "Compiled tests ($(BUILD_MOD))"
	@echo "Running tests..."
	$(foreach t, $(TESTS), ./$(t);)

ifdef DEMO
.phony: demo
demo: $(LINKER_SCRIPT) $(DEMO_BIN) $(SHADERS_OBJ) | $(DEMOS_BUILD)
	@echo "Compiled demo \"$(DEMO)\" ($(BUILD_MOD))"
	@echo "Running the demo:"
	$(DEMO_BIN)
else 
.phony: demo
demo:
	$(error Please specify the demo filename defining the DEMO symbol.)
endif

.phony: run
run: $(ELF)
	$(ELF)

$(DEMO_BIN): $(DEMO_SRC) $(MODS_OBJ) $(OBJ) $(DEMO_OBJ) | $(DEMOS_BIN_DIR)
	@mkdir -p $(dir $@)
	$(CPPC) $(LINKER_SCRIPT) -o $@ $(DEMO_OBJ) $(OBJ)  $(DEFAULT_LDLIBS) $(foreach l,$(LDLIBS),-l$(l)) $(LDFLAGS)

$(SHADERS_OBJ_DIR)/%.frag.spv: $(SHADERS_DIR)/%.frag | $(SHADERS_OBJ_DIR)
	$(SHC) $< -o $@

$(SHADERS_OBJ_DIR)/%.vert.spv: $(SHADERS_DIR)/%.vert | $(SHADERS_OBJ_DIR)
	$(SHC) $< -o $@

$(DEMOS_OBJ_DIR)/$(DEMO)/%.o: $(DEMOS_DIR)/$(DEMO)/%.c | $(DEMOS_OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(DEFAULT_FLAGS) -c $< -o $@ $(CFLAGS)

$(DEMOS_OBJ_DIR)/$(DEMO)/%.o: $(DEMOS_DIR)/$(DEMO)/%.cpp | $(DEMOS_OBJ_DIR) 
	@mkdir -p $(dir $@)
	$(CPPC) $(DEFAULT_FLAGS) -c $< -o $@ $(CPPFLAGS)

$(TESTS_BUILD)/%.cpp.exe: $(TEST_DIR)/%.test.cpp $(MODS_OBJ) $(TESTS_OBJ) | $(TESTS_BUILD) $(TESTS_EXECUTION_DIR)
	@mkdir -p $(dir $@)
	$(CPPC) $(LINKER_SCRIPT) $(DEFAULT_FLAGS) $< -o $@ $(TESTS_OBJ) $(CPPFLAGS) $(DEFAULT_LDLIBS) $(foreach l,$(LDLIBS),-l$(l)) $(LDFLAGS)

$(TESTS_BUILD)/%.c.exe: $(TEST_DIR)/%.test.c $(MODS_OBJ) $(TESTS_OBJ) | $(TESTS_BUILD) $(TESTS_EXECUTION_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(LINKER_SCRIPT) $(DEFAULT_FLAGS) $< -o $@ $(TESTS_OBJ) $(CFLAGS) $(DEFAULT_LDLIBS) $(foreach l,$(LDLIBS),-l$(l)) $(LDFLAGS)


$(ELF): $(MODS_OBJ) $(OBJ) $(LINKER_SCRIPT) | $(BIN_DIR)
	@echo "Building ELF file as '$@' ($(BUILD_MOD))"
	$(CPPC) $(LINKER_SCRIPT) -o $@ $(OBJ) $(DEFAULT_LDLIBS) $(foreach l,$(LDLIBS),-l$(l)) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(DEFAULT_FLAGS) -c $< -o $@ $(CFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) 
	@mkdir -p $(dir $@)
	$(CPPC) $(DEFAULT_FLAGS) -c $< -o $@ $(CPPFLAGS)

$(OBJ_DIR)/%.interface.o: $(MODS_DIR)/%.cppm | $(OBJ_DIR) 
	@mkdir -p $(dir $@)
	$(CPPC) $(DEFAULT_FLAGS) -x c++ -c $< -o $@ $(CPPFLAGS)

$(BUILD_ROOT):
	mkdir -p $@

$(BIN_DIR):
	mkdir -p $@

$(OBJ_DIR):
	mkdir -p $@

$(DEMOS_DIR):
	mkdir -p $@

$(DEMOS_BIN_DIR):
	mkdir -p $@

$(DEMOS_OBJ_DIR):
	mkdir -p $@

$(TESTS_BUILD):
	mkdir -p $@

$(SHADERS_OBJ_DIR):
	mkdir -p $@

$(LINKER_SCRIPT): $(LD_DIR)/$(LINKER_SCRIPT_TEMPLATE) | $(BUILD_ROOT)
	$(CPREPROC) -xc -I$(INC_DIR) $(LD_DIR)/$(LINKER_SCRIPT_TEMPLATE) -o $(LINKER_SCRIPT)

.phony: format
format:
	clang-format --assume-filename=filename.h $(SRC) $(INC) $(TESTS_SRC) $(DEMOS_SRC) -i --style=file 

.phony: clean
clean:
	@echo "Cleaning build artifacts of the '$(BUILD_ROOT)' directory"
	@$(RM) -rf $(BUILD_ROOT)

.phony: count
count: # Pour le fun
	@echo "Considered files extensions are : $(EXT_TO_COMPILE) $(EXT_INCLUDES) $(EXT_MODULES) $(EXT_OTHERS)"
	@find . -name "" $(foreach e,$(EXT_TO_COMPILE) $(EXT_INCLUDES) $(EXT_MODULES) $(EXT_OTHERS), -or -name "*.$(e)") | xargs wc -l | awk 'BEGIN {total = 0;}{if (NF == 2 && $$2 == "total") total += $$1;} END {print "Total lines count : " total}'

.phony: genstaticlib
genstaticlib: $(OBJ) | $(BIN_DIR)
	ar rcs $(BIN_DIR)/$(LIB_NAME).a $^
	@echo "Generating static library $(LIB_NAME).a ($(BUILD_MOD))"

.phony: gendynlib
gendynlib: $(OBJ) | $(BIN_DIR)
	$(CC) -shared -o $(BIN_DIR)/$(LIB_NAME).so $^
	@echo "Generating dynamic library $(LIB_NAME).so ($(BUILD_MOD))"

-include $(OBJ:.o=.d)

