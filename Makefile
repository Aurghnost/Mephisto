# $(VERBOSE).SILENT:
SRC_DIR=src
INC_DIR=include
MODS_DIR=modules
TEST_DIR=test
LD_DIR=ldscripts
LIB_DIR=lib
ELF_NAME=app
TEMPLATE_DIR=templates
DOCS_DIR=doc
DEMOS_DIR=demos
LIB_NAME=libmephisto

# Compilateurs C et C++
CPREPROC = gcc -E
CC = gcc
CPPC = g++
LINKER = ld

# Répertoires des builds (a priori inutile d'y toucher)
BUILD_ROOT = build
OBJ_DIR := $(BUILD_ROOT)/obj
BIN_DIR := $(BUILD_ROOT)/bin
TESTS_BUILD = $(BUILD_ROOT)/$(TEST_DIR)

DEMOS_BUILD = $(BUILD_ROOT)/$(DEMOS_DIR)
DEMOS_OBJ_DIR = $(DEMOS_BUILD)/obj
DEMOS_BIN_DIR = $(DEMOS_BUILD)/bin

# TODO : système en isolation
# Répertoire racine lors de l'exécution de tests : 
TESTS_EXECUTION_DIR=$(BUILD_ROOT)/tests_exec

GLOBAL_INCLUDES = # a priori toujours vide

LINKER_SCRIPT_TEMPLATE=link.template.ld
LINKER_SCRIPT = $(BUILD_ROOT)/link.ld

# Extensions
EXT_TO_COMPILE = c cpp 
EXT_MODULES = cppm
EXT_INCLUDES = h hpp tpp
EXT_OTHERS = json frag vert geom tesc tese comp glsl

# Librairies à ajouter au projet
LDLIBS = xcb xcb-sync xcb-xkb  vulkan

export VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json
export ASAN_OPTIONS=detect_leaks=1:fast_unwind_on_malloc=0:malloc_context_size=40 

# Drapeaux des compilateurs C et C++
CFLAGS = -masm=intel -mfpmath=sse  -mfma -m64 # Y a les extensions MMX, SSE1, SSE2 et AVX
CFLAGS += -mmmx -msse -msse2 -mavx2 # extensions d'instructions SIMD sur les flottants
CFLAGS += -mrdrnd -mrdseed # extensions pour les générations aléatoires physiques

CPPFLAGS = -std=c++26 -freflection -fmodules-ts # -masm=intel -mfpmath=sse  -mfma -m64 # Y a les extensions MMX, SSE1, SSE2 et AVX
CPPFLAGS += -mmmx -msse -msse2 -mavx2 # extensions d'instructions SIMD sur les flottants
CPPFLAGS += -mrdrnd -mrdseed # extensions pour les générations aléatoires physiques

###############################################
# LE CODE CI-DESSOUS NE DOIT PAS ETRE MODIFIE #
###############################################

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

MODS = $(foreach e,$(EXT_MODULES),$(shell find ./$(MODS_DIR)/ -name "*.$(e)"))
MODS := $(MODS:./%=%)

MODS_OBJ = $(MODS)
MODS_OBJ := $(MODS_OBJ:$(MODS_DIR)/%.cppm=$(OBJ_DIR)/%.interface.o)

OBJ = $(SRC) 
OBJ := $(OBJ:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
OBJ := $(OBJ:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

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
all: $(ELF)

.phony: test
test: $(LINKER_SCRIPT) $(TESTS) | $(TESTS_BUILD)
	@echo "Compiled tests ($(BUILD_MOD))"
	@echo "Running tests..."
	$(foreach t, $(TESTS), ./$(t);)

ifdef DEMO
.phony: demo
demo: $(LINKER_SCRIPT) $(DEMO_BIN) | $(DEMOS_BUILD)
	@echo "Compiled demo \"$(DEMO)\" ($(BUILD_MOD))"
	@echo "Running the demo..."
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

$(TESTS_EXECUTION_DIR):
	mkdir -p $@

$(LINKER_SCRIPT): $(LD_DIR)/$(LINKER_SCRIPT_TEMPLATE) | $(BUILD_ROOT)
	$(CPREPROC) -xc -I$(INC_DIR) $(LD_DIR)/$(LINKER_SCRIPT_TEMPLATE) -o $(LINKER_SCRIPT)

.phony: format
format:
	clang-format --assume-filename=filename.h $(SRC) $(INC) $(TESTS_SRC)  -i --style=file 


.phony: help
help:
	@echo "OPTIONS :"
	@echo "- BUILD=(debug|release) : specify if compiling must be in debug of release mode, default is 'debug'"
	@echo "Commands :"
	@echo "- run : compile and run the executable"
	@echo "- clean : clean (no shit !?) your compiled code to get only the sources"
	@echo "- genstaticlib : generate a library from your project code as '$(BIN_DIR)/$(LIB_NAME).a'"
	@echo "- help : display this (hopefully) helping message"
	@echo "- count : count the number of lines of your project, just to show off in front of 'friends' because you have none."
	@echo "EXAMPLES :"
	@echo "- make test"
	@echo "- make run BUILD=release"
	@echo "- make genstaticlib BUILD=release"
	@echo "- make clean"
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

