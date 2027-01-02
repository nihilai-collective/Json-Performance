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

#if JP_CI_RUN
	inline constexpr double convergence_threshold{ 5.0 };
	inline constexpr double rse_threshold{ 10.0 };
#else
	inline constexpr double convergence_threshold{ 2.5 };
	inline constexpr double rse_threshold{ 5.0 };
#endif

#if defined(NDEBUG)
	inline constexpr uint64_t measured_iteration_count{ 100 };
	inline constexpr uint64_t max_iteration_count{ 100000 };
#else
	inline constexpr uint64_t measured_iteration_count{ 20 };
	inline constexpr uint64_t max_iteration_count{ 100 };
#endif

	inline constexpr benchmarksuite::string_literal current_path{ benchmarksuite::get_current_path_impl() };
	inline constexpr benchmarksuite::string_literal base_path{ BASE_PATH };
	inline constexpr benchmarksuite::string_literal json_path{ base_path + "/json" };
	inline constexpr benchmarksuite::string_literal csv_out_path{ base_path + "/csv" + "/" + current_path };
	inline constexpr benchmarksuite::string_literal graphs_path{ base_path + "/graphs/" + current_path + "/" };
	inline constexpr benchmarksuite::string_literal jsonifier_library_name{ "Jsonifier (stage-1)" };
	inline constexpr benchmarksuite::string_literal simdjson_library_name{ "simdjson (stage-1)" };
	inline constexpr benchmarksuite::string_literal stage_name{ "Json-Performance: Stage-1 Parsing (SVE2, Pixel 10)" };

	inline constexpr benchmarksuite::stage_config_data config{ .measured_iteration_count = measured_iteration_count,
		.max_iteration_count															 = max_iteration_count,
		.convergence_threshold															 = convergence_threshold,
		.max_time_in_s																	 = 5,
		.rse_threshold																	 = rse_threshold,
		.clear_cpu_caches_before_iterations												 = true,
		.include_non_converged_results													 = true };

	using benchmark_stage = benchmarksuite::benchmark_stage<stage_name, config>;

	enum class json_libraries {
		jsonifier = 0,
		simdjson  = 1,
	};

	enum class test_flags : uint8_t {
		none	   = 0,
		minified   = 1 << 0,
		prettified = 1 << 1,
		formats	   = minified | prettified,
		all		   = formats,
	};

	inline constexpr test_flags operator|(test_flags lhs, test_flags rhs) noexcept {
		return static_cast<test_flags>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
	}

	inline constexpr test_flags operator&(test_flags lhs, test_flags rhs) noexcept {
		return static_cast<test_flags>(static_cast<uint8_t>(lhs) & static_cast<uint8_t>(rhs));
	}

	inline constexpr bool has_flags(test_flags value, test_flags flags) noexcept {
		return (value & flags) != test_flags::none;
	}

	inline constexpr test_flags complete_flags(test_flags value) noexcept {
		return has_flags(value, test_flags::formats) ? value : value | test_flags::formats;
	}

	template<json_libraries json_library, benchmarksuite::string_literal test_name, bool minified> struct library_traits;

	inline constexpr size_t pod_test_count{ 100000 };

	using pod_values = std::vector<std::string>;

	inline size_t total_element_size(const pod_values& values) {
		size_t total{};
		for (auto& value: values) {
			total += value.size();
		}
		return total;
	}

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
