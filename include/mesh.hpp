/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/mesh.hpp
 */

#pragma once

#include <common.hpp>

struct mesh_batch {
	std::vector<int64_t> indexRange;
	std::vector<int64_t> vertexRange;
	std::vector<int64_t> usedBones;
};

struct mesh_morph_targets {};

struct mesh_message {
	std::vector<mesh_batch> batches;
	mesh_morph_targets morphTargets;
	std::vector<double> positions;
	std::vector<double> tex0;
	std::vector<int64_t> colors;
	std::vector<std::vector<double>> influences;
	std::vector<double> normals;
	std::vector<int64_t> indices;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, mesh_batch& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"indexRange", "vertexRange", "usedBones">(obj, data_new.indexRange, data_new.vertexRange, data_new.usedBones);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, mesh_morph_targets&) {
	tests::get_object(val_new);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, mesh_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"batches", "morphTargets", "positions", "tex0", "colors", "influences", "normals", "indices">(obj, data_new.batches, data_new.morphTargets,
		data_new.positions, data_new.tex0, data_new.colors, data_new.influences, data_new.normals, data_new.indices);
}

template<> struct glz::meta<mesh_batch> {
	using value_type			= mesh_batch;
	static constexpr auto value = object("indexRange", &value_type::indexRange, "vertexRange", &value_type::vertexRange, "usedBones", &value_type::usedBones);
};

template<> struct glz::meta<mesh_morph_targets> {
	using value_type			= mesh_morph_targets;
	static constexpr auto value = object();
};

template<> struct glz::meta<mesh_message> {
	using value_type			= mesh_message;
	static constexpr auto value = object("batches", &value_type::batches, "morphTargets", &value_type::morphTargets, "positions", &value_type::positions, "tex0", &value_type::tex0,
		"colors", &value_type::colors, "influences", &value_type::influences, "normals", &value_type::normals, "indices", &value_type::indices);
};

template<> struct jsonifier::core<mesh_batch> {
	using value_type				 = mesh_batch;
	static constexpr auto parseValue = createValue<&value_type::indexRange, &value_type::vertexRange, &value_type::usedBones>();
};

template<> struct jsonifier::core<mesh_morph_targets> {
	using value_type				 = mesh_morph_targets;
	static constexpr auto parseValue = createValue();
};

template<> struct jsonifier::core<mesh_message> {
	using value_type				 = mesh_message;
	static constexpr auto parseValue = createValue<&value_type::batches, &value_type::morphTargets, &value_type::positions, &value_type::tex0, &value_type::colors,
		&value_type::influences, &value_type::normals, &value_type::indices>();
};

struct mesh_sparse_message {
	std::vector<double> positions;
	std::vector<int64_t> indices;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, mesh_sparse_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"positions", "indices">(obj, data_new.positions, data_new.indices);
}

template<> struct glz::meta<mesh_sparse_message> {
	using value_type			= mesh_sparse_message;
	static constexpr auto value = object("positions", &value_type::positions, "indices", &value_type::indices);
};

template<> struct jsonifier::core<mesh_sparse_message> {
	using value_type				 = mesh_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::positions, &value_type::indices>();
};
