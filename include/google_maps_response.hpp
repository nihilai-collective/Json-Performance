/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/google_maps_response.hpp
 */

#pragma once

#include <common.hpp>

struct distance_data {
	std::string text;
	int64_t value;
};

struct element {
	distance_data distance;
	distance_data duration;
	std::string status;
};

struct row {
	std::vector<element> elements;
};

struct google_maps_response_message {
	std::vector<std::string> destination_addresses;
	std::vector<std::string> origin_addresses;
	std::vector<row> rows;
	std::string status;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, distance_data& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"text", "value">(obj, data_new.text, data_new.value);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, element& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"distance", "duration", "status">(obj, data_new.distance, data_new.duration, data_new.status);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, row& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"elements">(obj, data_new.elements);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, google_maps_response_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"destination_addresses", "origin_addresses", "rows", "status">(obj, data_new.destination_addresses, data_new.origin_addresses, data_new.rows,
		data_new.status);
}

template<> struct glz::meta<distance_data> {
	using value_type			= distance_data;
	static constexpr auto value = object("text", &value_type::text, "value", &value_type::value);
};

template<> struct glz::meta<element> {
	using value_type			= element;
	static constexpr auto value = object("distance", &value_type::distance, "duration", &value_type::duration, "status", &value_type::status);
};

template<> struct glz::meta<row> {
	using value_type			= row;
	static constexpr auto value = object("elements", &value_type::elements);
};

template<> struct glz::meta<google_maps_response_message> {
	using value_type			= google_maps_response_message;
	static constexpr auto value = object("destination_addresses", &value_type::destination_addresses, "origin_addresses", &value_type::origin_addresses, "rows", &value_type::rows,
		"status", &value_type::status);
};

template<> struct jsonifier::core<distance_data> {
	using value_type				 = distance_data;
	static constexpr auto parseValue = createValue<&value_type::text, &value_type::value>();
};

template<> struct jsonifier::core<element> {
	using value_type				 = element;
	static constexpr auto parseValue = createValue<&value_type::distance, &value_type::duration, &value_type::status>();
};

template<> struct jsonifier::core<row> {
	using value_type				 = row;
	static constexpr auto parseValue = createValue<&value_type::elements>();
};

template<> struct jsonifier::core<google_maps_response_message> {
	using value_type				 = google_maps_response_message;
	static constexpr auto parseValue = createValue<&value_type::destination_addresses, &value_type::origin_addresses, &value_type::rows, &value_type::status>();
};

struct google_maps_distance_sparse {
	int64_t value;
};

struct google_maps_element_sparse {
	google_maps_distance_sparse distance;
	std::string status;
};

struct google_maps_row_sparse {
	std::vector<google_maps_element_sparse> elements;
};

struct google_maps_response_sparse_message {
	std::vector<google_maps_row_sparse> rows;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, google_maps_distance_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"value">(obj, data_new.value);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, google_maps_element_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"distance", "status">(obj, data_new.distance, data_new.status);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, google_maps_row_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"elements">(obj, data_new.elements);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, google_maps_response_sparse_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"rows">(obj, data_new.rows);
}

template<> struct glz::meta<google_maps_distance_sparse> {
	using value_type			= google_maps_distance_sparse;
	static constexpr auto value = object("value", &value_type::value);
};

template<> struct glz::meta<google_maps_element_sparse> {
	using value_type			= google_maps_element_sparse;
	static constexpr auto value = object("distance", &value_type::distance, "status", &value_type::status);
};

template<> struct glz::meta<google_maps_row_sparse> {
	using value_type			= google_maps_row_sparse;
	static constexpr auto value = object("elements", &value_type::elements);
};

template<> struct glz::meta<google_maps_response_sparse_message> {
	using value_type			= google_maps_response_sparse_message;
	static constexpr auto value = object("rows", &value_type::rows);
};

template<> struct jsonifier::core<google_maps_distance_sparse> {
	using value_type				 = google_maps_distance_sparse;
	static constexpr auto parseValue = createValue<&value_type::value>();
};

template<> struct jsonifier::core<google_maps_element_sparse> {
	using value_type				 = google_maps_element_sparse;
	static constexpr auto parseValue = createValue<&value_type::distance, &value_type::status>();
};

template<> struct jsonifier::core<google_maps_row_sparse> {
	using value_type				 = google_maps_row_sparse;
	static constexpr auto parseValue = createValue<&value_type::elements>();
};

template<> struct jsonifier::core<google_maps_response_sparse_message> {
	using value_type				 = google_maps_response_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::rows>();
};
