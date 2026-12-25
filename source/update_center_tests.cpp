/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/update_center_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view update_center_tests() {
		return test_registry<json_tests<"Update Center Test", update_center_message>, json_tests<"Update Center Reverse Test", update_center_message_reverse>,
			json_tests<"Update Center Sparse Test", update_center_sparse_message>, json_tests<"Update Center Sparse Reverse Test", update_center_sparse_message_reverse>>::view();
	}

	test_suite_view update_center_small_tests() {
		return test_registry<json_tests<"Update Center Small Test", update_center_message>, json_tests<"Update Center Small Reverse Test", update_center_message_reverse>,
			json_tests<"Update Center Small Sparse Test", update_center_sparse_message>,
			json_tests<"Update Center Small Sparse Reverse Test", update_center_sparse_message_reverse>>::view();
	}

	test_suite_view update_center_stream_tests() {
		return test_registry<stream_tests<"Update Center Stream Test", "Update Center Stream Test", update_center_plugin, record_stream_target_bytes>,
			stream_tests<"Update Center Stream Reverse Test", "Update Center Stream Test", update_center_plugin_reverse, record_stream_target_bytes>>::view();
	}

}
