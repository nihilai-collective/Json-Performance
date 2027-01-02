/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/google_maps_response_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view google_maps_response_tests() {
		return test_registry<json_tests<"Google Maps Response Test", google_maps_response_message>,
			json_tests<"Google Maps Response Reverse Test", google_maps_response_message_reverse>,
			json_tests<"Google Maps Response Sparse Test", google_maps_response_sparse_message>,
			json_tests<"Google Maps Response Sparse Reverse Test", google_maps_response_sparse_message_reverse>>::view();
	}

	test_suite_view google_maps_response_small_tests() {
		return test_registry<json_tests<"Google Maps Response Small Test", google_maps_response_message>,
			json_tests<"Google Maps Response Small Reverse Test", google_maps_response_message_reverse>,
			json_tests<"Google Maps Response Small Sparse Test", google_maps_response_sparse_message>,
			json_tests<"Google Maps Response Small Sparse Reverse Test", google_maps_response_sparse_message_reverse>>::view();
	}

	test_suite_view google_maps_response_stream_tests() {
		return test_registry<stream_tests<"Google Maps Response Stream Test", "Google Maps Response Stream Test", row, record_stream_target_bytes>,
			stream_tests<"Google Maps Response Stream Reverse Test", "Google Maps Response Stream Test", row_reverse, record_stream_target_bytes>>::view();
	}

}
