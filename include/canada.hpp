/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/canada.hpp
 */

#pragma once

#include <common.hpp>

struct geometry_data {
	std::string type;
	std::vector<std::vector<std::vector<double>>> coordinates;
};

struct properties_data {
	std::string name;
};

struct feature {
	std::string type;
	properties_data properties;
	geometry_data geometry;
};

struct canada_message {
	std::string type;
	std::vector<feature> features;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, geometry_data& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"type", "coordinates">(obj, data_new.type, data_new.coordinates);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, properties_data& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"name">(obj, data_new.name);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, feature& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"type", "properties", "geometry">(obj, data_new.type, data_new.properties, data_new.geometry);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, canada_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"type", "features">(obj, data_new.type, data_new.features);
}

template<> struct glz::meta<geometry_data> {
	using value_type			= geometry_data;
	static constexpr auto value = object("type", &value_type::type, "coordinates", &value_type::coordinates);
};

template<> struct glz::meta<properties_data> {
	using value_type			= properties_data;
	static constexpr auto value = object("name", &value_type::name);
};

template<> struct glz::meta<feature> {
	using value_type			= feature;
	static constexpr auto value = object("type", &value_type::type, "properties", &value_type::properties, "geometry", &value_type::geometry);
};

template<> struct glz::meta<canada_message> {
	using value_type			= canada_message;
	static constexpr auto value = object("type", &value_type::type, "features", &value_type::features);
};

template<> struct jsonifier::core<geometry_data> {
	using value_type				 = geometry_data;
	static constexpr auto parseValue = createValue<&value_type::type, &value_type::coordinates>();
};

template<> struct jsonifier::core<properties_data> {
	using value_type				 = properties_data;
	static constexpr auto parseValue = createValue<&value_type::name>();
};

template<> struct jsonifier::core<feature> {
	using value_type				 = feature;
	static constexpr auto parseValue = createValue<&value_type::type, &value_type::properties, &value_type::geometry>();
};

template<> struct jsonifier::core<canada_message> {
	using value_type				 = canada_message;
	static constexpr auto parseValue = createValue<&value_type::type, &value_type::features>();
};

struct canada_properties_sparse {
	std::string name;
};

struct canada_geometry_sparse {
	std::string type;
};

struct canada_feature_sparse {
	canada_properties_sparse properties;
	canada_geometry_sparse geometry;
};

struct canada_sparse_message {
	std::vector<canada_feature_sparse> features;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, canada_properties_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"name">(obj, data_new.name);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, canada_geometry_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"type">(obj, data_new.type);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, canada_feature_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"properties", "geometry">(obj, data_new.properties, data_new.geometry);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, canada_sparse_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"features">(obj, data_new.features);
}

template<> struct glz::meta<canada_properties_sparse> {
	using value_type			= canada_properties_sparse;
	static constexpr auto value = object("name", &value_type::name);
};

template<> struct glz::meta<canada_geometry_sparse> {
	using value_type			= canada_geometry_sparse;
	static constexpr auto value = object("type", &value_type::type);
};

template<> struct glz::meta<canada_feature_sparse> {
	using value_type			= canada_feature_sparse;
	static constexpr auto value = object("properties", &value_type::properties, "geometry", &value_type::geometry);
};

template<> struct glz::meta<canada_sparse_message> {
	using value_type			= canada_sparse_message;
	static constexpr auto value = object("features", &value_type::features);
};

template<> struct jsonifier::core<canada_properties_sparse> {
	using value_type				 = canada_properties_sparse;
	static constexpr auto parseValue = createValue<&value_type::name>();
};

template<> struct jsonifier::core<canada_geometry_sparse> {
	using value_type				 = canada_geometry_sparse;
	static constexpr auto parseValue = createValue<&value_type::type>();
};

template<> struct jsonifier::core<canada_feature_sparse> {
	using value_type				 = canada_feature_sparse;
	static constexpr auto parseValue = createValue<&value_type::properties, &value_type::geometry>();
};

template<> struct jsonifier::core<canada_sparse_message> {
	using value_type				 = canada_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::features>();
};
