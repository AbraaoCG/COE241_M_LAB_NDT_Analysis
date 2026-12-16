# Projeto COE241 — análise do dataset M-Lab NDT.
#   make         compila o programa e os testes
#   make test    roda os testes unitários
#   make run     roda o pipeline completo (tabelas e séries em out/)
#   make plots   desenha as figuras a partir de out/series (cria o .venv na 1a vez)
#   make all-results  test + run + plots
#   make report  gera as tabelas LaTeX e compila report/AbraaoGomes_NycolasSilva.pdf (requer tectonic)

CXX      ?= clang++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -pedantic
CPPFLAGS += -Isrc -MMD -MP

BUILD := build

SRC_LIB  := $(wildcard src/special/*.cpp src/dist/*.cpp src/stats/*.cpp src/mle/*.cpp \
                       src/bayes/*.cpp src/lrt/*.cpp src/io/*.cpp)
SRC_APP  := $(wildcard src/pipeline/*.cpp) src/main.cpp
SRC_TEST := tests/test_main.cpp

LIB_OBJ  := $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_LIB))
APP_OBJ  := $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_APP))
TEST_OBJ := $(patsubst %.cpp,$(BUILD)/%.o,$(SRC_TEST))

BIN      := $(BUILD)/ndt_analysis
TEST_BIN := $(BUILD)/ndt_tests
PY       := .venv/bin/python

.PHONY: all test run plots all-results report clean

all: $(BIN) $(TEST_BIN)

$(BIN): $(LIB_OBJ) $(APP_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_BIN): $(LIB_OBJ) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

run: $(BIN)
	./$(BIN)

$(PY):
	python3 -m venv .venv
	.venv/bin/pip install --quiet -r plots/requirements.txt

plots: $(PY)
	$(PY) plots/make_plots.py out

all-results: test run plots

clean:
	rm -rf $(BUILD)

-include $(LIB_OBJ:.o=.d) $(APP_OBJ:.o=.d) $(TEST_OBJ:.o=.d)

report:
	python3 -I report/make_tables.py out/tables report/generated
	cd report && tectonic AbraaoGomes_NycolasSilva.tex
