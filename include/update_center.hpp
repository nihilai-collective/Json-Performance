/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/update_center.hpp
 */

#pragma once

#include <common.hpp>

struct update_center_core {
	std::string buildDate;
	std::string name;
	std::string sha1;
	std::string url;
	std::string version;
};

struct update_center_dependency {
	std::string name;
	bool optional;
	std::string version;
};

struct update_center_developer {
	std::string developerId;
	std::string email;
	std::string name;
};

struct update_center_plugin {
	std::string buildDate;
	std::string compatibleSinceVersion;
	std::vector<update_center_dependency> dependencies;
	std::vector<update_center_developer> developers;
	std::string excerpt;
	std::string gav;
	std::vector<std::string> labels;
	std::string name;
	std::string previousTimestamp;
	std::string previousVersion;
	std::string releaseTimestamp;
	std::string requiredCore;
	std::string scm;
	std::string sha1;
	std::string title;
	std::string url;
	std::string version;
	std::string wiki;
};

struct update_center_signature {
	std::vector<std::string> certificates;
	std::string correct_digest;
	std::string correct_signature;
	std::string digest;
	std::string signature;
};

struct update_center_message {
	std::string connectionCheckUrl;
	update_center_core core;
	std::string id;
	std::unordered_map<std::string, update_center_plugin> plugins;
	update_center_signature signature;
	std::string updateCenterVersion;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_core& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "buildDate", data_new.buildDate);
	tests::get_field(obj, "name", data_new.name);
	tests::get_field(obj, "sha1", data_new.sha1);
	tests::get_field(obj, "url", data_new.url);
	tests::get_field(obj, "version", data_new.version);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_dependency& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "name", data_new.name);
	tests::get_field(obj, "optional", data_new.optional);
	tests::get_field(obj, "version", data_new.version);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_developer& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "developerId", data_new.developerId);
	tests::get_field_unordered(obj, "email", data_new.email);
	tests::get_field_unordered(obj, "name", data_new.name);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_plugin& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "buildDate", data_new.buildDate);
	tests::get_field_unordered(obj, "compatibleSinceVersion", data_new.compatibleSinceVersion);
	tests::get_field_unordered(obj, "dependencies", data_new.dependencies);
	tests::get_field_unordered(obj, "developers", data_new.developers);
	tests::get_field_unordered(obj, "excerpt", data_new.excerpt);
	tests::get_field_unordered(obj, "gav", data_new.gav);
	tests::get_field_unordered(obj, "labels", data_new.labels);
	tests::get_field_unordered(obj, "name", data_new.name);
	tests::get_field_unordered(obj, "previousTimestamp", data_new.previousTimestamp);
	tests::get_field_unordered(obj, "previousVersion", data_new.previousVersion);
	tests::get_field_unordered(obj, "releaseTimestamp", data_new.releaseTimestamp);
	tests::get_field_unordered(obj, "requiredCore", data_new.requiredCore);
	tests::get_field_unordered(obj, "scm", data_new.scm);
	tests::get_field_unordered(obj, "sha1", data_new.sha1);
	tests::get_field_unordered(obj, "title", data_new.title);
	tests::get_field_unordered(obj, "url", data_new.url);
	tests::get_field_unordered(obj, "version", data_new.version);
	tests::get_field_unordered(obj, "wiki", data_new.wiki);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_signature& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "certificates", data_new.certificates);
	tests::get_field(obj, "correct_digest", data_new.correct_digest);
	tests::get_field(obj, "correct_signature", data_new.correct_signature);
	tests::get_field(obj, "digest", data_new.digest);
	tests::get_field(obj, "signature", data_new.signature);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_message& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "connectionCheckUrl", data_new.connectionCheckUrl);
	tests::get_field(obj, "core", data_new.core);
	tests::get_field(obj, "id", data_new.id);
	tests::get_field(obj, "plugins", data_new.plugins);
	tests::get_field(obj, "signature", data_new.signature);
	tests::get_field(obj, "updateCenterVersion", data_new.updateCenterVersion);
}

template<> struct jsonifier::core<update_center_core> {
	using value_type				 = update_center_core;
	static constexpr auto parseValue = createValue<&value_type::buildDate, &value_type::name, &value_type::sha1, &value_type::url, &value_type::version>();
};

template<> struct jsonifier::core<update_center_dependency> {
	using value_type				 = update_center_dependency;
	static constexpr auto parseValue = createValue<&value_type::name, &value_type::optional, &value_type::version>();
};

template<> struct jsonifier::core<update_center_developer> {
	using value_type				 = update_center_developer;
	static constexpr auto parseValue = createValue<&value_type::developerId, &value_type::email, &value_type::name>();
};

template<> struct jsonifier::core<update_center_plugin> {
	using value_type				 = update_center_plugin;
	static constexpr auto parseValue = createValue<&value_type::buildDate, &value_type::compatibleSinceVersion, &value_type::dependencies, &value_type::developers,
		&value_type::excerpt, &value_type::gav, &value_type::labels, &value_type::name, &value_type::previousTimestamp, &value_type::previousVersion, &value_type::releaseTimestamp,
		&value_type::requiredCore, &value_type::scm, &value_type::sha1, &value_type::title, &value_type::url, &value_type::version, &value_type::wiki>();
};

template<> struct jsonifier::core<update_center_signature> {
	using value_type = update_center_signature;
	static constexpr auto parseValue =
		createValue<&value_type::certificates, &value_type::correct_digest, &value_type::correct_signature, &value_type::digest, &value_type::signature>();
};

template<> struct jsonifier::core<update_center_message> {
	using value_type = update_center_message;
	static constexpr auto parseValue =
		createValue<&value_type::connectionCheckUrl, &value_type::core, &value_type::id, &value_type::plugins, &value_type::signature, &value_type::updateCenterVersion>();
};

struct update_center_core_reverse {
	std::string version;
	std::string url;
	std::string sha1;
	std::string name;
	std::string buildDate;
};

struct update_center_dependency_reverse {
	std::string version;
	bool optional;
	std::string name;
};

struct update_center_developer_reverse {
	std::string name;
	std::string email;
	std::string developerId;
};

struct update_center_plugin_reverse {
	std::string wiki;
	std::string version;
	std::string url;
	std::string title;
	std::string sha1;
	std::string scm;
	std::string requiredCore;
	std::string releaseTimestamp;
	std::string previousVersion;
	std::string previousTimestamp;
	std::string name;
	std::vector<std::string> labels;
	std::string gav;
	std::string excerpt;
	std::vector<update_center_developer_reverse> developers;
	std::vector<update_center_dependency_reverse> dependencies;
	std::string compatibleSinceVersion;
	std::string buildDate;
};

struct update_center_signature_reverse {
	std::string signature;
	std::string digest;
	std::string correct_signature;
	std::string correct_digest;
	std::vector<std::string> certificates;
};

struct update_center_message_reverse {
	std::string updateCenterVersion;
	update_center_signature_reverse signature;
	std::unordered_map<std::string, update_center_plugin_reverse> plugins;
	std::string id;
	update_center_core_reverse core;
	std::string connectionCheckUrl;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_core_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "version", data_new.version);
	tests::get_field_unordered(obj, "url", data_new.url);
	tests::get_field_unordered(obj, "sha1", data_new.sha1);
	tests::get_field_unordered(obj, "name", data_new.name);
	tests::get_field_unordered(obj, "buildDate", data_new.buildDate);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_dependency_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "version", data_new.version);
	tests::get_field_unordered(obj, "optional", data_new.optional);
	tests::get_field_unordered(obj, "name", data_new.name);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_developer_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "name", data_new.name);
	tests::get_field_unordered(obj, "email", data_new.email);
	tests::get_field_unordered(obj, "developerId", data_new.developerId);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_plugin_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "wiki", data_new.wiki);
	tests::get_field_unordered(obj, "version", data_new.version);
	tests::get_field_unordered(obj, "url", data_new.url);
	tests::get_field_unordered(obj, "title", data_new.title);
	tests::get_field_unordered(obj, "sha1", data_new.sha1);
	tests::get_field_unordered(obj, "scm", data_new.scm);
	tests::get_field_unordered(obj, "requiredCore", data_new.requiredCore);
	tests::get_field_unordered(obj, "releaseTimestamp", data_new.releaseTimestamp);
	tests::get_field_unordered(obj, "previousVersion", data_new.previousVersion);
	tests::get_field_unordered(obj, "previousTimestamp", data_new.previousTimestamp);
	tests::get_field_unordered(obj, "name", data_new.name);
	tests::get_field_unordered(obj, "labels", data_new.labels);
	tests::get_field_unordered(obj, "gav", data_new.gav);
	tests::get_field_unordered(obj, "excerpt", data_new.excerpt);
	tests::get_field_unordered(obj, "developers", data_new.developers);
	tests::get_field_unordered(obj, "dependencies", data_new.dependencies);
	tests::get_field_unordered(obj, "compatibleSinceVersion", data_new.compatibleSinceVersion);
	tests::get_field_unordered(obj, "buildDate", data_new.buildDate);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_signature_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "signature", data_new.signature);
	tests::get_field_unordered(obj, "digest", data_new.digest);
	tests::get_field_unordered(obj, "correct_signature", data_new.correct_signature);
	tests::get_field_unordered(obj, "correct_digest", data_new.correct_digest);
	tests::get_field_unordered(obj, "certificates", data_new.certificates);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_message_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "updateCenterVersion", data_new.updateCenterVersion);
	tests::get_field_unordered(obj, "signature", data_new.signature);
	tests::get_field_unordered(obj, "plugins", data_new.plugins);
	tests::get_field_unordered(obj, "id", data_new.id);
	tests::get_field_unordered(obj, "core", data_new.core);
	tests::get_field_unordered(obj, "connectionCheckUrl", data_new.connectionCheckUrl);
}

template<> struct jsonifier::core<update_center_core_reverse> {
	using value_type				 = update_center_core_reverse;
	static constexpr auto parseValue = createValue<&value_type::version, &value_type::url, &value_type::sha1, &value_type::name, &value_type::buildDate>();
};

template<> struct jsonifier::core<update_center_dependency_reverse> {
	using value_type				 = update_center_dependency_reverse;
	static constexpr auto parseValue = createValue<&value_type::version, &value_type::optional, &value_type::name>();
};

template<> struct jsonifier::core<update_center_developer_reverse> {
	using value_type				 = update_center_developer_reverse;
	static constexpr auto parseValue = createValue<&value_type::name, &value_type::email, &value_type::developerId>();
};

template<> struct jsonifier::core<update_center_plugin_reverse> {
	using value_type				 = update_center_plugin_reverse;
	static constexpr auto parseValue = createValue<&value_type::wiki, &value_type::version, &value_type::url, &value_type::title, &value_type::sha1, &value_type::scm,
		&value_type::requiredCore, &value_type::releaseTimestamp, &value_type::previousVersion, &value_type::previousTimestamp, &value_type::name, &value_type::labels,
		&value_type::gav, &value_type::excerpt, &value_type::developers, &value_type::dependencies, &value_type::compatibleSinceVersion, &value_type::buildDate>();
};

template<> struct jsonifier::core<update_center_signature_reverse> {
	using value_type = update_center_signature_reverse;
	static constexpr auto parseValue =
		createValue<&value_type::signature, &value_type::digest, &value_type::correct_signature, &value_type::correct_digest, &value_type::certificates>();
};

template<> struct jsonifier::core<update_center_message_reverse> {
	using value_type = update_center_message_reverse;
	static constexpr auto parseValue =
		createValue<&value_type::updateCenterVersion, &value_type::signature, &value_type::plugins, &value_type::id, &value_type::core, &value_type::connectionCheckUrl>();
};

struct update_center_plugin_sparse {
	std::string name;
	std::string version;
};

struct update_center_sparse_message {
	std::unordered_map<std::string, update_center_plugin_sparse> plugins;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_plugin_sparse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "name", data_new.name);
	tests::get_field(obj, "version", data_new.version);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_sparse_message& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "plugins", data_new.plugins);
}

template<> struct jsonifier::core<update_center_plugin_sparse> {
	using value_type				 = update_center_plugin_sparse;
	static constexpr auto parseValue = createValue<&value_type::name, &value_type::version>();
};

template<> struct jsonifier::core<update_center_sparse_message> {
	using value_type				 = update_center_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::plugins>();
};

struct update_center_plugin_sparse_reverse {
	std::string version;
	std::string name;
};

struct update_center_sparse_message_reverse {
	std::unordered_map<std::string, update_center_plugin_sparse_reverse> plugins;
};

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_plugin_sparse_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "version", data_new.version);
	tests::get_field_unordered(obj, "name", data_new.name);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, update_center_sparse_message_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "plugins", data_new.plugins);
}

template<> struct jsonifier::core<update_center_plugin_sparse_reverse> {
	using value_type				 = update_center_plugin_sparse_reverse;
	static constexpr auto parseValue = createValue<&value_type::version, &value_type::name>();
};

template<> struct jsonifier::core<update_center_sparse_message_reverse> {
	using value_type				 = update_center_sparse_message_reverse;
	static constexpr auto parseValue = createValue<&value_type::plugins>();
};