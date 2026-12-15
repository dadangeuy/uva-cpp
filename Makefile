compile:
	test $${PROBLEM?Missing environment variable}
	cmake --build build --target 'p$(PROBLEM)'

test: compile
	test $${PROBLEM?Missing environment variable}
	ctest --test-dir build -R '^p$(PROBLEM)/' --output-on-failure