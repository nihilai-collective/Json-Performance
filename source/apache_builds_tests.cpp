/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/apache_builds_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view apache_builds_tests() {
		return test_registry<json_tests<"Apache Builds Test", apache_builds_message>, json_tests<"Apache Builds Reverse Test", apache_builds_message_reverse>,
			json_tests<"Apache Builds Sparse Test", apache_builds_sparse_message>, json_tests<"Apache Builds Sparse Reverse Test", apache_builds_sparse_message_reverse>>::view();
	}

	test_suite_view apache_builds_small_tests() {
		return test_registry<json_tests<"Apache Builds Small Test", apache_builds_message>, json_tests<"Apache Builds Small Reverse Test", apache_builds_message_reverse>,
			json_tests<"Apache Builds Small Sparse Test", apache_builds_sparse_message>,
			json_tests<"Apache Builds Small Sparse Reverse Test", apache_builds_sparse_message_reverse>>::view();
	}

	test_suite_view apache_builds_stream_tests() {
		return test_registry<stream_tests<"Apache Builds Stream Test", "Apache Builds Stream Test", job_data, record_stream_target_bytes>,
			stream_tests<"Apache Builds Stream Reverse Test", "Apache Builds Stream Test", job_data_reverse, record_stream_target_bytes>>::view();
	}

}
