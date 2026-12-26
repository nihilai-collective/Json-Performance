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
	std::optional<std::string> developerId;
	std::optional<std::string> email;
	std::optional<std::string> name;
};

struct update_center_plugin {
	std::string buildDate;
	std::optional<std::string> compatibleSinceVersion;
	std::vector<update_center_dependency> dependencies;
	std::vector<update_center_developer> developers;
	std::string excerpt;
	std::string gav;
	std::optional<std::vector<std::string>> labels;
	std::string name;
	std::optional<std::string> previousTimestamp;
	std::optional<std::string> previousVersion;
	std::string releaseTimestamp;
	std::string requiredCore;
	std::string scm;
	std::string sha1;
	std::string title;
	std::string url;
	std::string version;
	std::optional<std::string> wiki;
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

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_core& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"buildDate", "name", "sha1", "url", "version">(obj, data_new.buildDate, data_new.name, data_new.sha1, data_new.url, data_new.version);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_dependency& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"name", "optional", "version">(obj, data_new.name, data_new.optional, data_new.version);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_developer& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields_unordered<"developerId", "email", "name">(obj, data_new.developerId, data_new.email, data_new.name);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_plugin& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields_unordered<"buildDate", "compatibleSinceVersion", "dependencies", "developers", "excerpt", "gav", "labels", "name", "previousTimestamp", "previousVersion",
		"releaseTimestamp", "requiredCore", "scm", "sha1", "title", "url", "version", "wiki">(obj, data_new.buildDate, data_new.compatibleSinceVersion, data_new.dependencies,
		data_new.developers, data_new.excerpt, data_new.gav, data_new.labels, data_new.name, data_new.previousTimestamp, data_new.previousVersion, data_new.releaseTimestamp,
		data_new.requiredCore, data_new.scm, data_new.sha1, data_new.title, data_new.url, data_new.version, data_new.wiki);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_signature& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"certificates", "correct_digest", "correct_signature", "digest", "signature">(obj, data_new.certificates, data_new.correct_digest, data_new.correct_signature,
		data_new.digest, data_new.signature);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"connectionCheckUrl", "core", "id", "plugins", "signature", "updateCenterVersion">(obj, data_new.connectionCheckUrl, data_new.core, data_new.id,
		data_new.plugins, data_new.signature, data_new.updateCenterVersion);
}

template<> struct glz::meta<update_center_core> {
	using value_type = update_center_core;
	static constexpr auto value =
		object("buildDate", &value_type::buildDate, "name", &value_type::name, "sha1", &value_type::sha1, "url", &value_type::url, "version", &value_type::version);
};

template<> struct glz::meta<update_center_dependency> {
	using value_type			= update_center_dependency;
	static constexpr auto value = object("name", &value_type::name, "optional", &value_type::optional, "version", &value_type::version);
};

template<> struct glz::meta<update_center_developer> {
	using value_type			= update_center_developer;
	static constexpr auto value = object("developerId", &value_type::developerId, "email", &value_type::email, "name", &value_type::name);
};

template<> struct glz::meta<update_center_plugin> {
	using value_type			= update_center_plugin;
	static constexpr auto value = object("buildDate", &value_type::buildDate, "compatibleSinceVersion", &value_type::compatibleSinceVersion, "dependencies",
		&value_type::dependencies, "developers", &value_type::developers, "excerpt", &value_type::excerpt, "gav", &value_type::gav, "labels", &value_type::labels, "name",
		&value_type::name, "previousTimestamp", &value_type::previousTimestamp, "previousVersion", &value_type::previousVersion, "releaseTimestamp", &value_type::releaseTimestamp,
		"requiredCore", &value_type::requiredCore, "scm", &value_type::scm, "sha1", &value_type::sha1, "title", &value_type::title, "url", &value_type::url, "version",
		&value_type::version, "wiki", &value_type::wiki);
};

template<> struct glz::meta<update_center_signature> {
	using value_type			= update_center_signature;
	static constexpr auto value = object("certificates", &value_type::certificates, "correct_digest", &value_type::correct_digest, "correct_signature",
		&value_type::correct_signature, "digest", &value_type::digest, "signature", &value_type::signature);
};

template<> struct glz::meta<update_center_message> {
	using value_type			= update_center_message;
	static constexpr auto value = object("connectionCheckUrl", &value_type::connectionCheckUrl, "core", &value_type::core, "id", &value_type::id, "plugins", &value_type::plugins,
		"signature", &value_type::signature, "updateCenterVersion", &value_type::updateCenterVersion);
};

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

struct update_center_plugin_sparse {
	std::string name;
	std::string version;
};

struct update_center_sparse_message {
	std::unordered_map<std::string, update_center_plugin_sparse> plugins;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_plugin_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"name", "version">(obj, data_new.name, data_new.version);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, update_center_sparse_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"plugins">(obj, data_new.plugins);
}

template<> struct glz::meta<update_center_plugin_sparse> {
	using value_type			= update_center_plugin_sparse;
	static constexpr auto value = object("name", &value_type::name, "version", &value_type::version);
};

template<> struct glz::meta<update_center_sparse_message> {
	using value_type			= update_center_sparse_message;
	static constexpr auto value = object("plugins", &value_type::plugins);
};

template<> struct jsonifier::core<update_center_plugin_sparse> {
	using value_type				 = update_center_plugin_sparse;
	static constexpr auto parseValue = createValue<&value_type::name, &value_type::version>();
};

template<> struct jsonifier::core<update_center_sparse_message> {
	using value_type				 = update_center_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::plugins>();
};
