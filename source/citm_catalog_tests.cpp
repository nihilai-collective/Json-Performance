/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/citm_catalog_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view citm_catalog_tests() {
		return test_registry<json_tests<"CitmCatalog Test", citm_catalog_message>, json_tests<"CitmCatalog Reverse Test", citm_catalog_message_reverse>,
			json_tests<"CitmCatalog Sparse Test", citm_catalog_sparse_message>, json_tests<"CitmCatalog Sparse Reverse Test", citm_catalog_sparse_message_reverse>>::view();
	}

	test_suite_view citm_catalog_small_tests() {
		return test_registry<json_tests<"CitmCatalog Small Test", citm_catalog_message>, json_tests<"CitmCatalog Small Reverse Test", citm_catalog_message_reverse>,
			json_tests<"CitmCatalog Small Sparse Test", citm_catalog_sparse_message>,
			json_tests<"CitmCatalog Small Sparse Reverse Test", citm_catalog_sparse_message_reverse>>::view();
	}

	test_suite_view citm_catalog_stream_tests() {
		return test_registry<stream_tests<"CitmCatalog Stream Test", "CitmCatalog Stream Test", performance, record_stream_target_bytes>,
			stream_tests<"CitmCatalog Stream Reverse Test", "CitmCatalog Stream Test", performance_reverse, record_stream_target_bytes>>::view();
	}

}
