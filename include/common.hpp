/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/common.hpp
 */

#pragma once

#include <glaze/glaze.hpp>
#include <benchmarksuite>
#include <simdjson.h>
#include <jsonifier>
#include <filesystem>
#include <algorithm>
#include <sstream>
#include <csignal>
#include <cstdlib>
#include <atomic>
#include <array>
#include <span>

namespace tests {

	inline constexpr double convergence_threshold{ 2.5 };
	inline constexpr double rse_threshold{ 5.0 };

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
	inline constexpr benchmarksuite::string_literal json_out_path{ json_path + "/" + current_path };
	inline constexpr benchmarksuite::string_literal graphs_path{ base_path + "/graphs/" + current_path + "/" };
	inline constexpr benchmarksuite::string_literal jsonifier_library_name{ "Jsonifier" };
	inline constexpr benchmarksuite::string_literal jsonifier_two_stage_library_name{ "Jsonifier (two-stage)" };
	inline constexpr benchmarksuite::string_literal simdjson_library_name{ "simdjson (ondemand)" };
	inline constexpr benchmarksuite::string_literal simdjson_reflection_library_name{ "simdjson (reflection)" };
	inline constexpr benchmarksuite::string_literal glaze_library_name{ "Glaze" };
	inline constexpr benchmarksuite::string_literal stage_name{ "Json-Performance: Jsonifier (Fused vs Two-Stage) vs Glaze vs simdjson (AVX512, Intel)" };
	inline constexpr benchmarksuite::string_literal reused_suffix{ " (Reused)" };
	inline constexpr benchmarksuite::string_literal sparse_tag{ " Sparse" };

	inline constexpr uint64_t pod_reused_capacity{ 200 };

	template<typename value_type> using pod_reused_array = std::array<value_type, pod_reused_capacity>;

	using pod_values = pod_reused_array<std::string>;

	template<typename value_type> inline std::vector<value_type> pod_documents(const pod_reused_array<value_type>& values, uint64_t document_count) {
		return std::vector<value_type>(values.begin(), values.begin() + static_cast<std::ptrdiff_t>(document_count));
	}

	inline void check_pod_reused_capacity(uint64_t document_count) {
		if (document_count > pod_reused_capacity) {
			std::cout << "Pod corpus holds " << document_count << " documents, more than pod_reused_capacity (" << pod_reused_capacity << ")." << std::endl;
			std::exit(EXIT_FAILURE);
		}
	}

	enum class test_flags : uint8_t {
		none	   = 0,
		minified   = 1 << 0,
		prettified = 1 << 1,
		fresh	   = 1 << 2,
		reused	   = 1 << 3,
		read	   = 1 << 4,
		write	   = 1 << 5,
		formats	   = minified | prettified,
		modes	   = fresh | reused,
		directions = read | write,
		all		   = formats | modes | directions,
	};

	inline constexpr test_flags operator|(test_flags lhs, test_flags rhs) noexcept {
		return static_cast<test_flags>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
	}

	inline constexpr test_flags operator&(test_flags lhs, test_flags rhs) noexcept {
		return static_cast<test_flags>(static_cast<uint8_t>(lhs) & static_cast<uint8_t>(rhs));
	}

	inline constexpr bool has_flags(test_flags value_new, test_flags flags_new) noexcept {
		return (value_new & flags_new) != test_flags::none;
	}

	template<test_flags... axes> struct flag_completer {
		inline static constexpr test_flags impl(test_flags value_new) noexcept {
			((value_new = has_flags(value_new, axes) ? value_new : value_new | axes), ...);
			return value_new;
		}
	};

	inline constexpr test_flags complete_flags(test_flags value_new) noexcept {
		return flag_completer<test_flags::formats, test_flags::modes, test_flags::directions>::impl(value_new);
	}

	inline test_flags active_test_flags{ test_flags::all };

	enum class test_half : uint8_t {
		both,
		first,
		second,
	};

	template<benchmarksuite::string_literal test_name>
	inline constexpr bool is_reused_test{ test_name.operator std::string_view().ends_with(reused_suffix.operator std::string_view()) };

	template<benchmarksuite::string_literal test_name>
	inline constexpr bool is_sparse_test{ test_name.operator std::string_view().find(sparse_tag.operator std::string_view()) != std::string_view::npos };

	inline constexpr benchmarksuite::stage_config_data config{ .measured_iteration_count = measured_iteration_count,
		.max_iteration_count															 = max_iteration_count,
		.convergence_threshold															 = convergence_threshold,
		.max_time_in_s																	 = 5,
		.rse_threshold																	 = rse_threshold,
		.clear_cpu_caches_before_iterations												 = true,
		.include_non_converged_results													 = true };

	using benchmark_stage = benchmarksuite::benchmark_stage<stage_name, config>;

	template<benchmarksuite::string_literal test_name> inline constexpr test_flags mode_of_test{ is_reused_test<test_name> ? test_flags::reused : test_flags::fresh };

	template<benchmarksuite::string_literal test_name, benchmarksuite::string_literal library_name, typename functor_type, test_flags benchmark_mode = mode_of_test<test_name>>
	struct gated_benchmark {

		template<typename... arg_types> inline static void impl(arg_types&&... args_new) {
			if (!has_flags(active_test_flags, benchmark_mode)) {
				return;
			}
			benchmark_stage::template run_benchmark<test_name, library_name, functor_type>(std::forward<arg_types>(args_new)...);
		}
	};

	enum class test_types {
		parse	  = 0,
		serialize = 1,
		minify	  = 2,
		prettify  = 3,
		validate  = 4,
	};

	enum class json_libraries {
		jsonifier			= 0,
		glaze				= 1,
		simdjson			= 2,
		simdjson_reflection = 3,
		jsonifier_two_stage = 4,
	};

	template<json_libraries json_library>
	concept jsonifier_parse_library = json_library == json_libraries::jsonifier || json_library == json_libraries::jsonifier_two_stage;

	template<json_libraries json_library> struct jsonifier_parse_variant {
		static constexpr bool two_stage{ false };
		static constexpr benchmarksuite::string_literal library_name{ jsonifier_library_name };
		static constexpr benchmarksuite::string_literal file_tag{ "-jsonifier.json" };
	};

	template<> struct jsonifier_parse_variant<json_libraries::jsonifier_two_stage> {
		static constexpr bool two_stage{ true };
		static constexpr benchmarksuite::string_literal library_name{ jsonifier_two_stage_library_name };
		static constexpr benchmarksuite::string_literal file_tag{ "-jsonifier-two-stage.json" };
	};

	template<test_types test_type, json_libraries json_library, benchmarksuite::string_literal test_name, bool minified, typename test_data_type> struct library_traits;

	template<typename value_type> inline constexpr bool pod_allocates{ std::is_same_v<value_type, std::string> };

	template<typename value_type> inline constexpr test_flags pod_parse_mode{ pod_allocates<value_type> ? test_flags::reused : test_flags::modes };

	template<benchmarksuite::string_literal test_name, typename value_type>
	inline constexpr benchmarksuite::string_literal pod_parse_test_name{ [] {
		if constexpr (pod_allocates<value_type>) {
			return test_name + reused_suffix;
		} else {
			return test_name;
		}
	}() };

	template<typename value_type>
	concept pod_types = std::is_same_v<bool, value_type> || std::is_same_v<std::string, value_type> || std::is_same_v<int64_t, value_type> ||
		std::is_same_v<uint64_t, value_type> || std::is_same_v<double, value_type>;

#if SIMDJSON_STATIC_REFLECTION
	#define JP_SIMDJSON_RENAME(json_key) [[= simdjson::rename<json_key>]]
#else
	#define JP_SIMDJSON_RENAME(json_key)
#endif

	JSONIFIER_INLINE pod_values string_to_array(const std::string& json_data_new) {
		static constexpr std::string_view start_tag{ "[START]" };
		static constexpr std::string_view end_tag{ "[END]" };
		pod_values result;
		uint64_t count{};
		uint64_t start_pos{ json_data_new.find(start_tag) };
		while (start_pos != std::string::npos) {
			start_pos += start_tag.size();
			uint64_t end_pos{ json_data_new.find(end_tag, start_pos) };
			if (end_pos == std::string::npos) {
				end_pos = json_data_new.size();
			}
			if (count == pod_reused_capacity) {
				throw std::runtime_error{ "POD test file holds more values than pod_reused_capacity." };
			}
			std::string& sliced = result[count++];
			sliced.reserve(end_pos - start_pos + simdjson::SIMDJSON_PADDING);
			sliced.append(json_data_new, start_pos, end_pos - start_pos);
			start_pos = end_pos == json_data_new.size() ? std::string::npos : json_data_new.find(start_tag, end_pos + end_tag.size());
		}

		if (count != pod_reused_capacity) {
			throw std::runtime_error{ "POD test file holds fewer values than pod_reused_capacity." };
		}
		return result;
	}

	template<typename v_type>
	concept document_or_value =
		std::is_same_v<simdjson::ondemand::value, std::remove_cvref_t<v_type>> || std::is_same_v<simdjson::ondemand::document, std::remove_cvref_t<v_type>> ||
		std::is_same_v<simdjson::simdjson_result<simdjson::ondemand::document>, std::remove_cvref_t<v_type>>;

	template<tests::document_or_value simdjson_type, typename v_type> inline void get_value(simdjson_type val_new, v_type&);

	template<tests::document_or_value simdjson_type, typename v_type> inline void get_value(simdjson_type val_new, std::vector<v_type>& data_new);

	template<tests::document_or_value simdjson_type, typename k_type, typename v_type> inline void get_value(simdjson_type val_new, std::unordered_map<k_type, v_type>& data_new);

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::is_same_v<decltype(std::vector<bool>{}[0]), v_type>)
	JSONIFIER_INLINE void get_value(simdjson_type doc, v_type& msg) {
		msg = doc.get_bool();
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::is_same_v<v_type, std::string> || std::is_same_v<v_type, std::string_view>)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_string().value());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::is_same_v<v_type, bool> || std::is_same_v<decltype(std::vector<bool>{}[0]), std::remove_cvref_t<v_type>>)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_bool());
	}

	template<tests::document_or_value simdjson_type> JSONIFIER_INLINE void get_value(simdjson_type val_new, bool& data_new) {
		data_new = static_cast<bool>(val_new.get_bool());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::unsigned_integral<v_type> && sizeof(v_type) == 4)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_uint32());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::unsigned_integral<v_type> && sizeof(v_type) == 8)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_uint64());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::signed_integral<v_type> && sizeof(v_type) == 4)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_int32());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::signed_integral<v_type> && sizeof(v_type) == 8)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_int64());
	}

	template<tests::document_or_value simdjson_type, typename v_type>
		requires(std::floating_point<v_type>)
	JSONIFIER_INLINE void get_value(simdjson_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_double());
	}

	template<tests::document_or_value simdjson_type, typename t> JSONIFIER_INLINE void get_value(simdjson_type val_new, std::optional<t>& data_new) {
		if (val_new.is_null()) {
			data_new.reset();
			return;
		}
		get_value(val_new, data_new.emplace());
	}

	JSONIFIER_INLINE simdjson::ondemand::object get_object(simdjson::ondemand::value val_new) {
		return val_new.get_object();
	}

	JSONIFIER_INLINE simdjson::ondemand::array get_array(simdjson::ondemand::value val_new) {
		return val_new.get_array();
	}

	template<tests::document_or_value simdjson_type, typename v_type> inline void get_value(simdjson_type val_new, std::vector<v_type>& data_new) {
		for (auto element: get_array(val_new)) {
			get_value(element.value(), data_new.emplace_back());
		}
	}

	template<tests::document_or_value simdjson_type, typename k_type, typename v_type> inline void get_value(simdjson_type val_new, std::unordered_map<k_type, v_type>& data_new) {
		for (auto field: get_object(val_new)) {
			std::string_view unescaped{ field.unescaped_key().value() };
			auto [it, inserted] = data_new.try_emplace(k_type(unescaped.data(), unescaped.size()));
			get_value(field.value().value(), it->second);
		}
	}

	template<typename v_type> inline void get_field(simdjson::ondemand::object& obj, const char* key, v_type& data_new) {
		simdjson::ondemand::value val;
		if (auto result = obj.find_field(key).get(val); !result) {
			get_value(val, data_new);
		}
		return;
	}

	template<typename v_type> inline void get_field_unordered(simdjson::ondemand::object& obj, const char* key, v_type& data_new) {
		simdjson::ondemand::value val;
		if (auto result = obj.find_field_unordered(key).get(val); !result) {
			get_value(val, data_new);
		}
		return;
	}

#if JSONIFIER_COMPILER_MSVC
	template<simdjson::constevalutil::fixed_string... keys, typename... v_types> inline void get_fields(simdjson::ondemand::object& obj, v_types&... data_new) {
		(get_field(obj, keys.data, data_new), ...);
	}

	template<simdjson::constevalutil::fixed_string... keys, typename... v_types> inline void get_fields_unordered(simdjson::ondemand::object& obj, v_types&... data_new) {
		(get_field_unordered(obj, keys.data, data_new), ...);
	}
#else
	template<typename v_type> struct field_target {
		v_type& target;

		JSONIFIER_INLINE void operator()(simdjson::ondemand::value val_new) const {
			get_value(val_new, target);
		}
	};

	template<simdjson::constevalutil::fixed_string... keys, typename... v_types> inline void get_fields(simdjson::ondemand::object& obj, v_types&... data_new) {
		static_cast<void>(obj.template for_each<keys...>(field_target<v_types>{ data_new }...));
	}

	template<simdjson::constevalutil::fixed_string... keys, typename... v_types> inline void get_fields_unordered(simdjson::ondemand::object& obj, v_types&... data_new) {
		get_fields<keys...>(obj, data_new...);
	}
#endif

	template<tests::document_or_value simdjson_type, typename value_type> inline void get_value(simdjson_type val_new, value_type& data_new) {
		get_value(val_new.get_value(), data_new);
	}

	template<typename value_type> inline void clear_value(value_type& value);

	template<typename value_type, uint64_t... indices> inline void clear_members(value_type& value, std::integer_sequence<uint64_t, indices...>) {
		(clear_value(value.*(jsonifier::internal::getBecauseOtherLibAuthorsResolve<indices>(jsonifier::core<value_type>::parseValue).memberPtr)), ...);
	}

	template<typename value_type> inline void clear_value(value_type& value) {
		if constexpr (requires { value.clear(); }) {
			value.clear();
		} else if constexpr (requires { value.reset(); }) {
			value.reset();
		} else if constexpr (jsonifier::internal::jsonifier_object_types<value_type>) {
			clear_members(value, std::make_integer_sequence<uint64_t, jsonifier::internal::coreTupleSize<value_type>>{});
		} else {
			value = value_type{};
		}
	}

}
