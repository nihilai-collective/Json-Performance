/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/twitter_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view twitter_tests() {
		return test_registry<json_tests<"Twitter Test", twitter_message>, json_tests<"Twitter Reverse Test", twitter_message_reverse>,
			json_tests<"Twitter Sparse Test", twitter_sparse_message>, json_tests<"Twitter Sparse Reverse Test", twitter_sparse_message_reverse>>::view();
	}

	test_suite_view twitter_small_tests() {
		return test_registry<json_tests<"Twitter Small Test", twitter_message>, json_tests<"Twitter Small Reverse Test", twitter_message_reverse>,
			json_tests<"Twitter Small Sparse Test", twitter_sparse_message>, json_tests<"Twitter Small Sparse Reverse Test", twitter_sparse_message_reverse>>::view();
	}

	test_suite_view twitter_stream_tests() {
		return test_registry<stream_tests<"Twitter Stream Test", "Twitter Stream Test", status_data, record_stream_target_bytes>,
			stream_tests<"Twitter Stream Reverse Test", "Twitter Stream Test", status_data_reverse, record_stream_target_bytes>>::view();
	}

}
