/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/common.hpp
 */

#pragma once

#include <benchmarksuite>
#include <simdjson.h>
#include <jsonifier>
#include <array>
#include <algorithm>
#include <vector>

namespace tests {

	inline constexpr benchmarksuite::string_literal current_path{ benchmarksuite::get_current_path_impl() };
	inline constexpr benchmarksuite::string_literal base_path{ BASE_PATH };
	inline constexpr benchmarksuite::string_literal json_path{ base_path + "/json" };
	inline constexpr benchmarksuite::string_literal stage_name{ "Json-Performance: Correctness Validation (AVX512)" };

	inline constexpr size_t pod_test_count{ 100000 };

	using pod_values = std::vector<std::string>;

	inline pod_values string_to_array(const std::string& input) {
		static constexpr std::string_view start_tag{ "[START]" };
		static constexpr std::string_view end_tag{ "[END]" };
		pod_values result;
		result.reserve(pod_test_count);
		uint64_t start_pos{ input.find(start_tag) };
		while (start_pos != std::string::npos) {
			start_pos += start_tag.size();
			const uint64_t end_pos{ std::min(static_cast<uint64_t>(input.find(end_tag, start_pos)), static_cast<uint64_t>(input.size())) };
			std::string& sliced = result.emplace_back();
			sliced.reserve(end_pos - start_pos + simdjson::SIMDJSON_PADDING);
			sliced.append(input, start_pos, end_pos - start_pos);
			start_pos = input.find(start_tag, end_pos);
		}
		if (result.size() != pod_test_count) {
			throw std::runtime_error{ "POD test file holds " + std::to_string(result.size()) + " values, expected " + std::to_string(pod_test_count) + "." };
		}
		return result;
	}

}