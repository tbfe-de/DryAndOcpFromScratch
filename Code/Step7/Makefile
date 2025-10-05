include ../MakeSettings

show-targets:
	@echo "==== available targets"
	@echo "make run-tests - compile and run the tests"
	@echo "make tests     - only compile the tests"
	@echo "make clean     - remove compile products"

run-tests: tests
	@./tests

tests: MyFloatArray20.h
tests: MyFloatArray20.cpp
tests: MyStringArray20.h
tests: MyStringArray20.cpp
tests: main.cpp
	$(CppCompiler) -std=$(CppStandard) *.cpp -o $@

clean:
	rm -f a.out core *.o tests

PHONY: compile run-tests clean