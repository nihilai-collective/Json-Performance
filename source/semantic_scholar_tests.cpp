/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/semantic_scholar_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view semantic_scholar_tests() {
		return test_registry<json_tests<"Semantic Scholar Test", semantic_scholar_message>, json_tests<"Semantic Scholar Reverse Test", semantic_scholar_message_reverse>,
			json_tests<"Semantic Scholar Sparse Test", semantic_scholar_sparse_message>,
			json_tests<"Semantic Scholar Sparse Reverse Test", semantic_scholar_sparse_message_reverse>>::view();
	}

	test_suite_view semantic_scholar_small_tests() {
		return test_registry<json_tests<"Semantic Scholar Small Test", semantic_scholar_message>,
			json_tests<"Semantic Scholar Small Reverse Test", semantic_scholar_message_reverse>, json_tests<"Semantic Scholar Small Sparse Test", semantic_scholar_sparse_message>,
			json_tests<"Semantic Scholar Small Sparse Reverse Test", semantic_scholar_sparse_message_reverse>>::view();
	}

	test_suite_view semantic_scholar_stream_tests() {
		return test_registry<stream_tests<"Semantic Scholar Stream Test", "Semantic Scholar Stream Test", semantic_scholar_paper, record_stream_target_bytes>,
			stream_tests<"Semantic Scholar Stream Reverse Test", "Semantic Scholar Stream Test", semantic_scholar_paper_reverse, record_stream_target_bytes>>::view();
	}

}
