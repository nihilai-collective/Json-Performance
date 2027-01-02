/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/citm_catalog.hpp
 */

#pragma once

#include <common.hpp>

struct audience_sub_category_names {
	JP_SIMDJSON_RENAME("337100890") std::string the337100890;
};

struct names {};

struct event {
	std::optional<std::string> description;
	int64_t id;
	std::optional<std::string> logo;
	std::string name;
	std::vector<int64_t> subTopicIds;
	std::optional<std::string> subjectCode;
	std::optional<std::string> subtitle;
	std::vector<int64_t> topicIds;
};

struct price {
	int64_t amount;
	int64_t audienceSubCategoryId;
	int64_t seatCategoryId;
};

struct area {
	int64_t areaId;
	std::vector<int64_t> blockIds;
};

struct seat_category {
	std::vector<area> areas;
	int64_t seatCategoryId;
};

struct venue_names {
	std::string PLEYEL_PLEYEL;
};

struct performance {
	int64_t eventId;
	int64_t id;
	std::optional<std::string> logo;
	std::optional<std::string> name;
	std::vector<price> prices;
	std::vector<seat_category> seatCategories;
	std::optional<std::string> seatMapImage;
	int64_t start;
	std::string venueCode;
};

struct citm_catalog_message {
	std::unordered_map<std::string, std::string> areaNames;
	audience_sub_category_names audienceSubCategoryNames;
	names blockNames;
	std::unordered_map<std::string, event> events;
	std::vector<performance> performances;
	std::unordered_map<std::string, std::string> seatCategoryNames;
	std::unordered_map<std::string, std::string> subTopicNames;
	names subjectNames;
	std::unordered_map<std::string, std::string> topicNames;
	std::unordered_map<std::string, std::vector<int64_t>> topicSubTopics;
	venue_names venueNames;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, audience_sub_category_names& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"337100890">(obj, data_new.the337100890);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, names&) {
	tests::get_object(val_new);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, event& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"description", "id", "logo", "name", "subTopicIds", "subjectCode", "subtitle", "topicIds">(obj, data_new.description, data_new.id, data_new.logo,
		data_new.name, data_new.subTopicIds, data_new.subjectCode, data_new.subtitle, data_new.topicIds);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, price& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"amount", "audienceSubCategoryId", "seatCategoryId">(obj, data_new.amount, data_new.audienceSubCategoryId, data_new.seatCategoryId);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, area& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"areaId", "blockIds">(obj, data_new.areaId, data_new.blockIds);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, seat_category& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"areas", "seatCategoryId">(obj, data_new.areas, data_new.seatCategoryId);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, venue_names& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"PLEYEL_PLEYEL">(obj, data_new.PLEYEL_PLEYEL);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, performance& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"eventId", "id", "logo", "name", "prices", "seatCategories", "seatMapImage", "start", "venueCode">(obj, data_new.eventId, data_new.id, data_new.logo,
		data_new.name, data_new.prices, data_new.seatCategories, data_new.seatMapImage, data_new.start, data_new.venueCode);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, citm_catalog_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"areaNames", "audienceSubCategoryNames", "blockNames", "events", "performances", "seatCategoryNames", "subTopicNames", "subjectNames", "topicNames",
		"topicSubTopics", "venueNames">(obj, data_new.areaNames, data_new.audienceSubCategoryNames, data_new.blockNames, data_new.events, data_new.performances,
		data_new.seatCategoryNames, data_new.subTopicNames, data_new.subjectNames, data_new.topicNames, data_new.topicSubTopics, data_new.venueNames);
}

template<> struct glz::meta<audience_sub_category_names> {
	using value_type			= audience_sub_category_names;
	static constexpr auto value = object("337100890", &value_type::the337100890);
};

template<> struct glz::meta<names> {
	using value_type			= names;
	static constexpr auto value = object();
};

template<> struct glz::meta<event> {
	using value_type			= event;
	static constexpr auto value = object("description", &value_type::description, "id", &value_type::id, "logo", &value_type::logo, "name", &value_type::name, "subTopicIds",
		&value_type::subTopicIds, "subjectCode", &value_type::subjectCode, "subtitle", &value_type::subtitle, "topicIds", &value_type::topicIds);
};

template<> struct glz::meta<price> {
	using value_type			= price;
	static constexpr auto value = object("amount", &value_type::amount, "audienceSubCategoryId", &value_type::audienceSubCategoryId, "seatCategoryId", &value_type::seatCategoryId);
};

template<> struct glz::meta<area> {
	using value_type			= area;
	static constexpr auto value = object("areaId", &value_type::areaId, "blockIds", &value_type::blockIds);
};

template<> struct glz::meta<seat_category> {
	using value_type			= seat_category;
	static constexpr auto value = object("areas", &value_type::areas, "seatCategoryId", &value_type::seatCategoryId);
};

template<> struct glz::meta<venue_names> {
	using value_type			= venue_names;
	static constexpr auto value = object("PLEYEL_PLEYEL", &value_type::PLEYEL_PLEYEL);
};

template<> struct glz::meta<performance> {
	using value_type = performance;
	static constexpr auto value =
		object("eventId", &value_type::eventId, "id", &value_type::id, "logo", &value_type::logo, "name", &value_type::name, "prices", &value_type::prices, "seatCategories",
			&value_type::seatCategories, "seatMapImage", &value_type::seatMapImage, "start", &value_type::start, "venueCode", &value_type::venueCode);
};

template<> struct glz::meta<citm_catalog_message> {
	using value_type = citm_catalog_message;
	static constexpr auto value =
		object("areaNames", &value_type::areaNames, "audienceSubCategoryNames", &value_type::audienceSubCategoryNames, "blockNames", &value_type::blockNames, "events",
			&value_type::events, "performances", &value_type::performances, "seatCategoryNames", &value_type::seatCategoryNames, "subTopicNames", &value_type::subTopicNames,
			"subjectNames", &value_type::subjectNames, "topicNames", &value_type::topicNames, "topicSubTopics", &value_type::topicSubTopics, "venueNames", &value_type::venueNames);
};

template<> struct jsonifier::core<audience_sub_category_names> {
	using value_type				 = audience_sub_category_names;
	static constexpr auto parseValue = createValue<makeJsonEntity<&value_type::the337100890, "337100890">()>();
};

template<> struct jsonifier::core<names> {
	using value_type				 = names;
	static constexpr auto parseValue = createValue();
};

template<> struct jsonifier::core<event> {
	using value_type				 = event;
	static constexpr auto parseValue = createValue<&value_type::description, &value_type::id, &value_type::logo, &value_type::name, &value_type::subTopicIds,
		&value_type::subjectCode, &value_type::subtitle, &value_type::topicIds>();
};

template<> struct jsonifier::core<price> {
	using value_type				 = price;
	static constexpr auto parseValue = createValue<&value_type::amount, &value_type::audienceSubCategoryId, &value_type::seatCategoryId>();
};

template<> struct jsonifier::core<area> {
	using value_type				 = area;
	static constexpr auto parseValue = createValue<&value_type::areaId, &value_type::blockIds>();
};

template<> struct jsonifier::core<seat_category> {
	using value_type				 = seat_category;
	static constexpr auto parseValue = createValue<&value_type::areas, &value_type::seatCategoryId>();
};

template<> struct jsonifier::core<venue_names> {
	using value_type				 = venue_names;
	static constexpr auto parseValue = createValue<&value_type::PLEYEL_PLEYEL>();
};

template<> struct jsonifier::core<performance> {
	using value_type				 = performance;
	static constexpr auto parseValue = createValue<&value_type::eventId, &value_type::id, &value_type::logo, &value_type::name, &value_type::prices, &value_type::seatCategories,
		&value_type::seatMapImage, &value_type::start, &value_type::venueCode>();
};

template<> struct jsonifier::core<citm_catalog_message> {
	using value_type = citm_catalog_message;
	static constexpr auto parseValue =
		createValue<&value_type::areaNames, &value_type::audienceSubCategoryNames, &value_type::blockNames, &value_type::events, &value_type::performances,
			&value_type::seatCategoryNames, &value_type::subTopicNames, &value_type::subjectNames, &value_type::topicNames, &value_type::topicSubTopics, &value_type::venueNames>();
};

struct citm_performance_sparse {
	int64_t id;
	int64_t start;
	std::string venueCode;
};

struct citm_catalog_sparse_message {
	std::vector<citm_performance_sparse> performances;
};

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, citm_performance_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"id", "start", "venueCode">(obj, data_new.id, data_new.start, data_new.venueCode);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, citm_catalog_sparse_message& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"performances">(obj, data_new.performances);
}

template<> struct glz::meta<citm_performance_sparse> {
	using value_type			= citm_performance_sparse;
	static constexpr auto value = object("id", &value_type::id, "start", &value_type::start, "venueCode", &value_type::venueCode);
};

template<> struct glz::meta<citm_catalog_sparse_message> {
	using value_type			= citm_catalog_sparse_message;
	static constexpr auto value = object("performances", &value_type::performances);
};

template<> struct jsonifier::core<citm_performance_sparse> {
	using value_type				 = citm_performance_sparse;
	static constexpr auto parseValue = createValue<&value_type::id, &value_type::start, &value_type::venueCode>();
};

template<> struct jsonifier::core<citm_catalog_sparse_message> {
	using value_type				 = citm_catalog_sparse_message;
	static constexpr auto parseValue = createValue<&value_type::performances>();
};
