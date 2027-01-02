/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/mesh_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view mesh_tests() {
		return test_registry<json_tests<"Mesh Test", mesh_message>, json_tests<"Mesh Reverse Test", mesh_message_reverse>, json_tests<"Mesh Sparse Test", mesh_sparse_message>,
			json_tests<"Mesh Sparse Reverse Test", mesh_sparse_message_reverse>>::view();
	}

	test_suite_view mesh_small_tests() {
		return test_registry<json_tests<"Mesh Small Test", mesh_message>, json_tests<"Mesh Small Reverse Test", mesh_message_reverse>,
			json_tests<"Mesh Small Sparse Test", mesh_sparse_message>, json_tests<"Mesh Small Sparse Reverse Test", mesh_sparse_message_reverse>>::view();
	}

}
