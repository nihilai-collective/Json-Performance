/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/discord_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view discord_tests() {
		return test_registry<json_tests<"Discord Test", discord_message>, json_tests<"Discord Reverse Test", discord_message_reverse>,
			json_tests<"Discord Sparse Test", discord_sparse_message>, json_tests<"Discord Sparse Reverse Test", discord_sparse_message_reverse>>::view();
	}

	test_suite_view discord_small_tests() {
		return test_registry<json_tests<"Discord Small Test", discord_message>, json_tests<"Discord Small Reverse Test", discord_message_reverse>,
			json_tests<"Discord Small Sparse Test", discord_sparse_message>, json_tests<"Discord Small Sparse Reverse Test", discord_sparse_message_reverse>>::view();
	}

}
