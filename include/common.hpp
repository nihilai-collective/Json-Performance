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
#include <filesystem>
#include <algorithm>
#include <csignal>
#include <cstdlib>
#include <sstream>
#include <atomic>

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
	inline constexpr benchmarksuite::string_literal json_out_path{ json_path + "/" + current_path };
	inline constexpr benchmarksuite::string_literal graphs_path{ base_path + "/graphs/" + current_path + "/" };
	inline constexpr benchmarksuite::string_literal jsonifier_library_name{ "Jsonifier (generic)" };
	inline constexpr benchmarksuite::string_literal simdjson_library_name{ "simdjson (ondemand)" };
	inline constexpr benchmarksuite::string_literal stage_name{ "Json-Performance: Generic Parsing & Streaming vs simdjson On Demand" };
	inline constexpr benchmarksuite::string_literal reused_suffix{ " (Reused)" };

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
		formats	   = minified | prettified,
		modes	   = fresh | reused,
		all		   = formats | modes,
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

	inline constexpr test_flags widen_axis(test_flags value, test_flags axis) noexcept {
		return has_flags(value, axis) ? value : value | axis;
	}

	inline constexpr test_flags complete_flags(test_flags value) noexcept {
		return widen_axis(widen_axis(value, test_flags::formats), test_flags::modes);
	}

	inline test_flags active_test_flags{ test_flags::all };

	template<benchmarksuite::string_literal test_name>
	inline constexpr bool is_reused_test{ test_name.operator std::string_view().ends_with(reused_suffix.operator std::string_view()) };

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

		template<typename... arg_types> inline static void impl(arg_types&&... args) {
			if (!has_flags(active_test_flags, benchmark_mode)) {
				return;
			}
			benchmark_stage::template run_benchmark<test_name, library_name, functor_type>(std::forward<arg_types>(args)...);
		}
	};

	enum class json_libraries {
		jsonifier_generic = 0,
		simdjson		  = 1,
	};

	template<json_libraries json_library, benchmarksuite::string_literal test_name_new, bool minified, typename test_data_type> struct library_traits;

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

	inline pod_values string_to_array(const std::string& input) {
		pod_values result;
		static constexpr std::string_view start_tag = "[START]";
		static constexpr std::string_view end_tag	= "[END]";
		size_t count								= 0;
		size_t pos									= 0;

		while (true) {
			size_t start_pos = input.find(start_tag, pos);
			if (start_pos == std::string::npos) {
				break;
			}
			start_pos += start_tag.size();

			size_t end_pos = input.find(end_tag, start_pos);
			if (end_pos == std::string::npos) {
				size_t slice_length = input.size() - start_pos;
				std::string sliced;
				sliced.reserve(slice_length + simdjson::SIMDJSON_PADDING);
				sliced.append(input, start_pos, slice_length);
				if (count == pod_reused_capacity) {
					throw std::runtime_error{ "POD test file holds more values than pod_reused_capacity." };
				}
				result[count++] = std::move(sliced);
				break;
			}

			size_t slice_length = end_pos - start_pos;
			std::string sliced;
			sliced.reserve(slice_length + simdjson::SIMDJSON_PADDING);
			sliced.append(input, start_pos, slice_length);
			if (count == pod_reused_capacity) {
				throw std::runtime_error{ "POD test file holds more values than pod_reused_capacity." };
			}
			result[count++] = std::move(sliced);

			pos = end_pos + end_tag.size();
		}

		if (count != pod_reused_capacity) {
			throw std::runtime_error{ "POD test file holds fewer values than pod_reused_capacity." };
		}
		return result;
	}

	template<typename v_type>
	concept simdjson_document_or_value =
		std::is_same_v<simdjson::ondemand::value, std::remove_cvref_t<v_type>> || std::is_same_v<simdjson::ondemand::document, std::remove_cvref_t<v_type>> ||
		std::is_same_v<simdjson::simdjson_result<simdjson::ondemand::document>, std::remove_cvref_t<v_type>>;

	template<typename v_type>
	concept generic_document_or_value = std::is_same_v<jsonifier::generic::generic_value<false>, std::remove_cvref_t<v_type>> ||
		std::is_same_v<jsonifier::generic::generic_document<false>, std::remove_cvref_t<v_type>> ||
		std::is_same_v<jsonifier::generic::generic_value<true>, std::remove_cvref_t<v_type>> ||
		std::is_same_v<jsonifier::generic::generic_document<true>, std::remove_cvref_t<v_type>>;

	template<typename v_type>
	concept document_or_value = simdjson_document_or_value<v_type> || generic_document_or_value<v_type>;

	template<simdjson_document_or_value doc_or_v_type, typename v_type> inline void get_value(doc_or_v_type val_new, v_type&);

	template<simdjson_document_or_value doc_or_v_type, typename v_type> inline void get_value(doc_or_v_type val_new, std::vector<v_type>& data_new);

	template<simdjson_document_or_value doc_or_v_type, typename k_type, typename v_type> inline void get_value(doc_or_v_type val_new, std::unordered_map<k_type, v_type>& data_new);

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::is_same_v<decltype(std::vector<bool>{}[0]), v_type>)
	JSONIFIER_INLINE void get_value(doc_or_v_type doc, v_type& msg) {
		msg = doc.get_bool();
	}

	template<simdjson_document_or_value doc_or_v_type> JSONIFIER_INLINE void get_value(doc_or_v_type val_new, std::nullptr_t&) {
		val_new.is_null();
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::is_same_v<v_type, std::string> || std::is_same_v<v_type, std::string_view>)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_string().value());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::is_same_v<v_type, bool> || std::is_same_v<decltype(std::vector<bool>{}[0]), std::remove_cvref_t<v_type>>)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_bool());
	}

	template<simdjson_document_or_value doc_or_v_type> JSONIFIER_INLINE void get_value(doc_or_v_type val_new, bool& data_new) {
		data_new = static_cast<bool>(val_new.get_bool());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::unsigned_integral<v_type> && sizeof(v_type) == 4)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_uint32());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::unsigned_integral<v_type> && sizeof(v_type) == 8)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_uint64());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::signed_integral<v_type> && sizeof(v_type) == 4)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_int32());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::signed_integral<v_type> && sizeof(v_type) == 8)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_int64());
	}

	template<simdjson_document_or_value doc_or_v_type, typename v_type>
		requires(std::floating_point<v_type>)
	JSONIFIER_INLINE void get_value(doc_or_v_type val_new, v_type& data_new) {
		data_new = static_cast<v_type>(val_new.get_double());
	}

	template<simdjson_document_or_value doc_or_v_type, typename t> JSONIFIER_INLINE void get_value(doc_or_v_type val_new, std::optional<t>& data_new) {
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

	template<simdjson_document_or_value doc_or_v_type, typename v_type> inline void get_value(doc_or_v_type val_new, std::vector<v_type>& data_new) {
		for (auto element: get_array(val_new)) {
			get_value(element.value(), data_new.emplace_back());
		}
	}

	template<simdjson_document_or_value doc_or_v_type, typename k_type, typename v_type>
	inline void get_value(doc_or_v_type val_new, std::unordered_map<k_type, v_type>& data_new) {
		for (auto field: tests::get_object(val_new)) {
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

	template<simdjson_document_or_value doc_or_v_type, typename value_type> JSONIFIER_INLINE void get_value(doc_or_v_type val_new, value_type& data_new) {
		tests::get_value(val_new.get_value(), data_new);
	}

	template<generic_document_or_value generic_type, typename v_type> inline void get_value(generic_type val_new, v_type&);

	template<generic_document_or_value generic_type, typename v_type> inline void get_value(generic_type val_new, std::vector<v_type>& data_new);

	template<generic_document_or_value generic_type, typename k_type, typename v_type> inline void get_value(generic_type val_new, std::unordered_map<k_type, v_type>& data_new);

	template<generic_document_or_value generic_type> JSONIFIER_INLINE void get_value(generic_type val_new, std::nullptr_t&) {
		static_cast<void>(val_new.isNull());
	}

	template<generic_document_or_value generic_type> JSONIFIER_INLINE void get_value(generic_type val_new, std::string& data_new) {
		static_cast<void>(val_new.getString(data_new));
	}

	template<generic_document_or_value generic_type> JSONIFIER_INLINE void get_value(generic_type val_new, std::string_view& data_new) {
		static_cast<void>(val_new.getString(data_new));
	}

	template<generic_document_or_value generic_type, typename v_type>
		requires(std::is_same_v<decltype(std::vector<bool>{}[0]), std::remove_cvref_t<v_type>>)
	JSONIFIER_INLINE void get_value(generic_type val_new, v_type& data_new) {
		bool value{};
		static_cast<void>(val_new.getBool(value));
		data_new = value;
	}

	template<generic_document_or_value generic_type> JSONIFIER_INLINE void get_value(generic_type val_new, bool& data_new) {
		static_cast<void>(val_new.getBool(data_new));
	}

	template<generic_document_or_value generic_type, typename v_type>
		requires(std::unsigned_integral<v_type> && !std::is_same_v<v_type, bool>)
	JSONIFIER_INLINE void get_value(generic_type val_new, v_type& data_new) {
		if constexpr (std::is_same_v<v_type, uint64_t>) {
			static_cast<void>(val_new.getUint64(data_new));
		} else {
			uint64_t value{};
			static_cast<void>(val_new.getUint64(value));
			data_new = static_cast<v_type>(value);
		}
	}

	template<generic_document_or_value generic_type, typename v_type>
		requires(std::signed_integral<v_type>)
	JSONIFIER_INLINE void get_value(generic_type val_new, v_type& data_new) {
		if constexpr (std::is_same_v<v_type, int64_t>) {
			static_cast<void>(val_new.getInt64(data_new));
		} else {
			int64_t value{};
			static_cast<void>(val_new.getInt64(value));
			data_new = static_cast<v_type>(value);
		}
	}

	template<generic_document_or_value generic_type, typename v_type>
		requires(std::floating_point<v_type>)
	JSONIFIER_INLINE void get_value(generic_type val_new, v_type& data_new) {
		if constexpr (std::is_same_v<v_type, double>) {
			static_cast<void>(val_new.getDouble(data_new));
		} else {
			double value{};
			static_cast<void>(val_new.getDouble(value));
			data_new = static_cast<v_type>(value);
		}
	}

	template<generic_document_or_value generic_type, typename t> JSONIFIER_INLINE void get_value(generic_type val_new, std::optional<t>& data_new) {
		if (val_new.isNull()) {
			data_new.reset();
			return;
		}
		get_value(val_new, data_new.emplace());
	}

	template<bool minified> JSONIFIER_INLINE jsonifier::generic::generic_object<minified> get_object(const jsonifier::generic::generic_value<minified>& val_new) {
		return val_new.getObject();
	}

	template<bool minified> JSONIFIER_INLINE jsonifier::generic::generic_array<minified> get_array(const jsonifier::generic::generic_value<minified>& val_new) {
		return val_new.getArray();
	}

	template<generic_document_or_value generic_type, typename v_type> inline void get_value(generic_type val_new, std::vector<v_type>& data_new) {
		if constexpr (std::floating_point<v_type> || (std::integral<v_type> && !std::same_as<v_type, bool>)) {
			static_cast<void>(val_new.getArray(data_new));
		} else {
			for (auto element: get_array(val_new)) {
				get_value(element, data_new.emplace_back());
			}
		}
	}

	template<generic_document_or_value generic_type, typename k_type, typename v_type> inline void get_value(generic_type val_new, std::unordered_map<k_type, v_type>& data_new) {
		for (auto field_result: tests::get_object(val_new)) {
			std::string_view unescaped{};
			static_cast<void>(field_result.unescapedKey(unescaped));
			auto [it, inserted] = data_new.try_emplace(k_type(unescaped.data(), unescaped.size()));
			get_value(field_result.value(), it->second);
		}
	}

	template<bool minified, typename v_type> inline void get_field(jsonifier::generic::generic_object<minified>& obj, const char* key, v_type& data_new) {
		if (auto val{ obj.findField(key) }; val.error() == jsonifier::internal::parse_statuses::success) {
			get_value(val, data_new);
		}
	}

	template<bool minified, typename v_type> inline void get_field_unordered(jsonifier::generic::generic_object<minified>& obj, const char* key, v_type& data_new) {
		if (auto val{ obj.findFieldUnordered(key) }; val.error() == jsonifier::internal::parse_statuses::success) {
			get_value(val, data_new);
		}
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