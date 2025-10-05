include ../MakeSettings

show-targets:
	@echo "==== available targets"
	@echo "make run-tests - compile and run the tests"
	@echo "make tests     - only compile the tests"
	@echo "make clean     - remove compile products"

run-tests: tests
	@./tests

tests: MyArray_Base.h
tests: MyArray_Base.cpp
tests: MyThrowingArray.h
tests: MyThrowingArray.cpp
tests: MyUncheckedArray.h
tests: MyUncheckedArray.cpp
tests: main.cpp
	$(CppCompiler) -std=$(CppStandard) *.cpp -o $@

clean:
	rm -f a.out core *.o tests

PHONY: compile run-tests clean
