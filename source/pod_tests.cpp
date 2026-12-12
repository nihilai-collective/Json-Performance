/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/pod_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view pod_test_suite() {
		return test_registry<pod_tests<"Bool Test", bool, test_flags::read | test_flags::reused>, pod_tests<"String Test", std::string, test_flags::write | test_flags::fresh>>::view();
	}

}
