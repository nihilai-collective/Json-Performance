/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/instruments_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view instruments_tests() {
		return test_registry<json_tests<"Instruments Test", instruments_message>, json_tests<"Instruments Sparse Test", instruments_sparse_message, test_flags::read>>::view();
	}

	test_suite_view instruments_small_tests() {
		return test_registry<json_tests<"Instruments Small Test", instruments_message>,
			json_tests<"Instruments Small Sparse Test", instruments_sparse_message, test_flags::read>>::view();
	}

}
