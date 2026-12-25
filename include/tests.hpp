/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/tests.hpp
 */

#pragma once

#include <common.hpp>

namespace tests {

	template<benchmarksuite::string_literal label, benchmarksuite::string_literal org_repo, benchmarksuite::string_literal commit> consteval auto make_commit_row() {
		return benchmarksuite::string_literal{ "| " + label + ": [" + commit + "](https://github.com/" + org_repo + "/commit/" + commit + ")  \n" };
	}

	consteval auto make_section00() {
		using system_info = benchmarksuite::system_info_data<benchmarksuite::benchmark_types::cpu>;
		return benchmarksuite::string_literal{ "# " + stage_name + "\nCorrectness validation of JSON libraries (Compiled and run on " + system_info::os_id + " " +
			system_info::os_version + " using the " + system_info::compiler_id + " " + system_info::compiler_version + " compiler).  \n\nLatest results: (" };
	}

	consteval auto make_section01() {
		return benchmarksuite::string_literal{ "#### Here are the commits we used:\n----\n" + make_commit_row<"Jsonifier", "nihilai-collective/Jsonifier", JSONIFIER_COMMIT>() +
			make_commit_row<"simdjson", "simdjson/simdjson", SIMDJSON_COMMIT>() };
	}

	inline std::string make_section02() {
		return std::format("\n#### Active Implementations:\n"
						   "| Library | Active Implementation |\n"
						   "| ------- | --------------------- |\n"
						   "| Jsonifier | `{}` |\n"
						   "| simdjson (stage-1) | `{}` |\n"
						   "\n>> In these tests we are comparing the 'json structural tape' that each library generates during its 'stage-1' parsing. We read the simdjson tape "
						   "straight out of upstream simdjson's internal `dom_parser_implementation` after `stage1()`, no fork or patch needed.  \n\n",
			jsonifier::cpuArchName, simdjson::get_active_implementation()->name());
	}

	struct comparison_context {
		std::vector<uint32_t> indices{};

		inline comparison_context() {
			indices.reserve(4096);
		}
	};

	using simdjson_stage1_parser = std::unique_ptr<simdjson::internal::dom_parser_implementation>;

	inline simdjson_stage1_parser make_simdjson_stage1_parser(size_t capacity) {
		simdjson_stage1_parser parser;
		if (simdjson::get_active_implementation()->create_dom_parser_implementation(capacity, simdjson::DEFAULT_MAX_DEPTH, parser) != simdjson::SUCCESS) {
			throw std::runtime_error{ "Failed to create the simdjson stage-1 parser." };
		}
		return parser;
	}

	inline bool collect_simdjson_tape(comparison_context& context, const std::string& json_data_in) {
		context.indices.clear();
		auto parser = make_simdjson_stage1_parser(json_data_in.size());
		if (parser->stage1(std::bit_cast<const uint8_t*>(json_data_in.data()), json_data_in.size(), simdjson::stage1_mode::regular) != simdjson::SUCCESS) {
			return false;
		}
		context.indices.resize(parser->n_structural_indexes);
		std::copy_n(parser->structural_indexes.get(), context.indices.size(), context.indices.data());
		return true;
	}

	struct element_comparison_result {
		bool matched{ true };
		size_t structural_count{};
		std::string failure_message{};
	};

	inline element_comparison_result compare_element(std::string_view test_str, const std::string& json_data_in) {
		element_comparison_result result{};
		comparison_context jsonifier_context{};
		jsonifier::jsonifier_core<> jsonifier_parser{};
		jsonifier_parser.parseJsonForComparison<jsonifier::parse_options{ .partialRead = true }>(jsonifier_context, json_data_in);

		comparison_context simdjson_context{};
		collect_simdjson_tape(simdjson_context, json_data_in);

		if (jsonifier_context.indices.size() != simdjson_context.indices.size()) {
			std::cerr << "Count mismatch for " << test_str << ": Jsonifier=" << jsonifier_context.indices.size() << ", simdjson =" << simdjson_context.indices.size() << std::endl;
			result.matched		   = false;
			result.failure_message = "**MISMATCH:** Jsonifier produced " + std::to_string(jsonifier_context.indices.size()) + " structurals, simdjson produced " +
				std::to_string(simdjson_context.indices.size()) + ".\n\n";
			return result;
		}

		auto [j_it, s_it] = std::mismatch(jsonifier_context.indices.begin(), jsonifier_context.indices.end(), simdjson_context.indices.begin());
		if (j_it != jsonifier_context.indices.end()) {
			auto idx = std::distance(jsonifier_context.indices.begin(), j_it);
			std::cerr << "Structural index mismatch in " << test_str << " at tape index " << idx << " (Jsonifier=" << *j_it << ", simdjson =" << *s_it << ")" << std::endl;
			result.matched		   = false;
			result.failure_message = "**MISMATCH:** Value divergence starting at index " + std::to_string(idx) + ". ❌\n\n";
			return result;
		}

		result.structural_count = jsonifier_context.indices.size();
		return result;
	}

	template<benchmarksuite::string_literal test_name, bool is_pod> inline bool execute_test(std::string& newer_string) {
		static constexpr std::string_view test_str{ test_name };
		std::string full_path;
		full_path.reserve(json_path.size() + 1 + test_str.size() + 5);
		full_path += std::string_view{ json_path };
		full_path += "/";
		full_path += test_str;
		full_path += ".json";

		std::conditional_t<is_pod, pod_values, std::array<std::string, 1>> json_elements;
		if constexpr (is_pod) {
			json_elements = string_to_array(benchmarksuite::file_handle::get(full_path));
		} else {
			json_elements[0] = benchmarksuite::file_handle::get(full_path);
		}

		newer_string += "\n----\n### ";
		newer_string += test_str;
		newer_string += " Structural Comparison\n\n";

		size_t total_structurals{};
		for (size_t x = 0; x < json_elements.size(); ++x) {
			auto result = compare_element(test_str, json_elements[x]);
			if (!result.matched) {
				if constexpr (is_pod) {
					newer_string += "Element ";
					newer_string += std::to_string(x);
					newer_string += " of ";
					newer_string += std::to_string(json_elements.size());
					newer_string += ": ";
				}
				newer_string += result.failure_message;
				return false;
			}
			total_structurals += result.structural_count;
		}

		std::cout << "All " << total_structurals << " structurals match for test: " << test_str << std::endl;
		newer_string += "All **";
		newer_string += std::to_string(total_structurals);
		newer_string += "** structurals";
		if constexpr (is_pod) {
			newer_string += " across **";
			newer_string += std::to_string(json_elements.size());
			newer_string += "** elements";
		}
		newer_string += " match between Jsonifier and simdjson . ✅\n\n";
		return true;
	}

	template<benchmarksuite::string_literal test_name, bool is_pod> inline bool execute_test_pair(std::string& newer_string) {
		if constexpr (is_pod) {
			return execute_test<test_name, true>(newer_string);
		} else {
			bool passed{ execute_test<test_name + " (Minified)", false>(newer_string) };
			passed &= execute_test<test_name + " (Prettified)", false>(newer_string);
			return passed;
		}
	}

	inline int32_t test_function() {
		if (benchmarksuite::system_info_data<benchmarksuite::benchmark_types::cpu>::device_name().find("AVX512") == std::string_view::npos) {
			return 1;
		}
		std::string newer_string{ make_section00().operator std::string() + benchmarksuite::get_time() + ")\n" + make_section01().operator std::string() + make_section02() };
		newer_string.reserve(16384);
		bool all_passed = true;
		all_passed &= execute_test_pair<"Bool Test", true>(newer_string);
		all_passed &= execute_test_pair<"Double Test", true>(newer_string);
		all_passed &= execute_test_pair<"Int64 Test", true>(newer_string);
		all_passed &= execute_test_pair<"String Test", true>(newer_string);
		all_passed &= execute_test_pair<"Uint64 Test", true>(newer_string);
		all_passed &= execute_test_pair<"Apache Builds Test", false>(newer_string);
		all_passed &= execute_test_pair<"Canada Test", false>(newer_string);
		all_passed &= execute_test_pair<"CitmCatalog Test", false>(newer_string);
		all_passed &= execute_test_pair<"Discord Test", false>(newer_string);
		all_passed &= execute_test_pair<"Github Events Test", false>(newer_string);
		all_passed &= execute_test_pair<"Google Maps Response Test", false>(newer_string);
		all_passed &= execute_test_pair<"Instruments Test", false>(newer_string);
		all_passed &= execute_test_pair<"Marine IK Test", false>(newer_string);
		all_passed &= execute_test_pair<"Mesh Test", false>(newer_string);
		all_passed &= execute_test_pair<"Semantic Scholar Test", false>(newer_string);
		all_passed &= execute_test_pair<"Twitter Test", false>(newer_string);
		all_passed &= execute_test_pair<"Update Center Test", false>(newer_string);
		benchmarksuite::file_handle::save_file(newer_string, base_path + "/" + current_path + ".md");
		std::cout << "Md Data: " << newer_string << std::endl;
		return static_cast<int32_t>(!all_passed);
	}
}