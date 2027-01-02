/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/mesh_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view mesh_tests() {
		return test_registry<json_tests<"Mesh Test", mesh_message>, json_tests<"Mesh Sparse Test", mesh_sparse_message, test_flags::read>>::view();
	}

	test_suite_view mesh_small_tests() {
		return test_registry<json_tests<"Mesh Small Test", mesh_message>, json_tests<"Mesh Small Sparse Test", mesh_sparse_message, test_flags::read>>::view();
	}

}
