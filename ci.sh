#!/bin/bash

echo "Formatting with clang"
clang-format -i main.c

echo "Running cppchecks..."
cppcheck --enable=all --error-exitcode=1 --suppress=missingIncludeSystem andra.c || {
	echo "Static analysis failed"
	exit 1
}

echo "Building..."
clang -o test main.c



