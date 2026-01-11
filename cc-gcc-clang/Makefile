SRC = benchmark.c
BIN = benchmark
CFLAGS = -O3 -march=native -pipe

CSV_RUNTIME = runtime_results.csv
CSV_COMPILE = compile_results.csv

.PHONY: gcc clang all clean init

define COMPILE_AND_RUN
	@{ time $(1) $(CFLAGS) -DCOMPILER_NAME=\"$(1)\" \
		$(SRC) -o $(BIN); } 2>> $(CSV_COMPILE)
	@./$(BIN)
endef

init:
	@echo "compiler,real,user,sys" > $(CSV_COMPILE)
	@echo "test,platform,compiler,time_seconds,peak_rss_mb" > $(CSV_RUNTIME)

cc:
	$(call COMPILE_AND_RUN,cc)

gcc:
	$(call COMPILE_AND_RUN,gcc)

clang:
	$(call COMPILE_AND_RUN,clang)

all:
	@$(MAKE) clean
	@$(MAKE) init
	@$(MAKE) cc
	@$(MAKE) gcc
	@$(MAKE) clang

clean:
	rm -f $(BIN) *.csv
