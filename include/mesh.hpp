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

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_batch& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "indexRange", data_new.indexRange);
	tests::get_field(obj, "vertexRange", data_new.vertexRange);
	tests::get_field(obj, "usedBones", data_new.usedBones);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_morph_targets&) {
	tests::get_object(val_new);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_message& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "batches", data_new.batches);
	tests::get_field(obj, "morphTargets", data_new.morphTargets);
	tests::get_field(obj, "positions", data_new.positions);
	tests::get_field(obj, "tex0", data_new.tex0);
	tests::get_field(obj, "colors", data_new.colors);
	tests::get_field(obj, "influences", data_new.influences);
	tests::get_field(obj, "normals", data_new.normals);
	tests::get_field(obj, "indices", data_new.indices);
}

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

struct mesh_batch_reverse {
	std::vector<int64_t> usedBones;
	std::vector<int64_t> vertexRange;
	std::vector<int64_t> indexRange;
};

struct mesh_morph_targets_reverse {};

struct mesh_message_reverse {
	std::vector<int64_t> indices;
	std::vector<double> normals;
	std::vector<std::vector<double>> influences;
	std::vector<int64_t> colors;
	std::vector<double> tex0;
	std::vector<double> positions;
	mesh_morph_targets_reverse morphTargets;
	std::vector<mesh_batch_reverse> batches;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_batch_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "usedBones", data_new.usedBones);
	tests::get_field_unordered(obj, "vertexRange", data_new.vertexRange);
	tests::get_field_unordered(obj, "indexRange", data_new.indexRange);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_morph_targets_reverse&) {
	tests::get_object(val_new);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_message_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "indices", data_new.indices);
	tests::get_field_unordered(obj, "normals", data_new.normals);
	tests::get_field_unordered(obj, "influences", data_new.influences);
	tests::get_field_unordered(obj, "colors", data_new.colors);
	tests::get_field_unordered(obj, "tex0", data_new.tex0);
	tests::get_field_unordered(obj, "positions", data_new.positions);
	tests::get_field_unordered(obj, "morphTargets", data_new.morphTargets);
	tests::get_field_unordered(obj, "batches", data_new.batches);
}

template<> struct jsonifier::core<mesh_batch_reverse> {
	using value_type				 = mesh_batch_reverse;
	static constexpr auto parseValue = createValue<&value_type::usedBones, &value_type::vertexRange, &value_type::indexRange>();
};

template<> struct jsonifier::core<mesh_morph_targets_reverse> {
	using value_type				 = mesh_morph_targets_reverse;
	static constexpr auto parseValue = createValue();
};

template<> struct jsonifier::core<mesh_message_reverse> {
	using value_type				 = mesh_message_reverse;
	static constexpr auto parseValue = createValue<&value_type::indices, &value_type::normals, &value_type::influences, &value_type::colors, &value_type::tex0,
		&value_type::positions, &value_type::morphTargets, &value_type::batches>();
};

struct mesh_sparse_message {
	std::vector<double> positions;
	std::vector<int64_t> indices;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_sparse_message& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "positions", data_new.positions);
	tests::get_field(obj, "indices", data_new.indices);
}

template<> struct jsonifier::core<mesh_sparse_message> {
	using value_type				 = mesh_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::positions, &value_type::indices>();
};

struct mesh_sparse_message_reverse {
	std::vector<int64_t> indices;
	std::vector<double> positions;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, mesh_sparse_message_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "indices", data_new.indices);
	tests::get_field_unordered(obj, "positions", data_new.positions);
}

template<> struct jsonifier::core<mesh_sparse_message_reverse> {
	using value_type				 = mesh_sparse_message_reverse;
	static constexpr auto parseValue = createValue<&value_type::indices, &value_type::positions>();
};