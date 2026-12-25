/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/instruments_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view instruments_tests() {
		return test_registry<json_tests<"Instruments Test", instruments_message>, json_tests<"Instruments Reverse Test", instruments_message_reverse>,
			json_tests<"Instruments Sparse Test", instruments_sparse_message>, json_tests<"Instruments Sparse Reverse Test", instruments_sparse_message_reverse>>::view();
	}

	test_suite_view instruments_small_tests() {
		return test_registry<json_tests<"Instruments Small Test", instruments_message>, json_tests<"Instruments Small Reverse Test", instruments_message_reverse>,
			json_tests<"Instruments Small Sparse Test", instruments_sparse_message>,
			json_tests<"Instruments Small Sparse Reverse Test", instruments_sparse_message_reverse>>::view();
	}

	test_suite_view instruments_stream_tests() {
		return test_registry<stream_tests<"Instruments Stream Test", "Instruments Stream Test", pattern, record_stream_target_bytes>,
			stream_tests<"Instruments Stream Reverse Test", "Instruments Stream Test", pattern_reverse, record_stream_target_bytes>>::view();
	}

}
