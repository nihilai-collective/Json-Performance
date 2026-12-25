/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/semantic_scholar_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view semantic_scholar_tests() {
		return test_registry<json_tests<"Semantic Scholar Test", semantic_scholar_message>,
			json_tests<"Semantic Scholar Sparse Test", semantic_scholar_sparse_message, test_flags::read>>::view();
	}

	test_suite_view semantic_scholar_small_tests() {
		return test_registry<json_tests<"Semantic Scholar Small Test", semantic_scholar_message>,
			json_tests<"Semantic Scholar Small Sparse Test", semantic_scholar_sparse_message, test_flags::read>>::view();
	}

}
