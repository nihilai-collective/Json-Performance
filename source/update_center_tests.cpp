/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/update_center_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view update_center_tests() {
		return test_registry<json_tests<"Update Center Test", update_center_message>,
			json_tests<"Update Center Sparse Test", update_center_sparse_message, test_flags::read>>::view();
	}

	test_suite_view update_center_small_tests() {
		return test_registry<json_tests<"Update Center Small Test", update_center_message>,
			json_tests<"Update Center Small Sparse Test", update_center_sparse_message, test_flags::read>>::view();
	}

}
