/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * include/semantic_scholar.hpp
 */

#pragma once

#include <common.hpp>

struct semantic_scholar_author {
	std::string name;
	std::vector<std::string> ids;
};

struct semantic_scholar_paper {
	std::vector<std::string> entities;
	std::string magId;
	std::string journalVolume;
	std::string journalPages;
	std::string pmid;
	std::vector<std::string> fieldsOfStudy;
	std::optional<int64_t> year;
	std::vector<std::string> outCitations;
	std::string s2Url;
	std::string s2PdfUrl;
	std::string id;
	std::vector<semantic_scholar_author> authors;
	std::string journalName;
	std::string paperAbstract;
	std::vector<std::string> inCitations;
	std::vector<std::string> pdfUrls;
	std::string title;
	std::string doi;
	std::vector<std::string> sources;
	std::string doiUrl;
	std::string venue;
};

using semantic_scholar_message = std::vector<semantic_scholar_paper>;

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, semantic_scholar_author& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields<"name", "ids">(obj, data_new.name, data_new.ids);
}

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, semantic_scholar_paper& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields_unordered<"entities", "magId", "journalVolume", "journalPages", "pmid", "fieldsOfStudy", "year", "outCitations", "s2Url", "s2PdfUrl", "id", "authors",
		"journalName", "paperAbstract", "inCitations", "pdfUrls", "title", "doi", "sources", "doiUrl", "venue">(obj, data_new.entities, data_new.magId, data_new.journalVolume,
		data_new.journalPages, data_new.pmid, data_new.fieldsOfStudy, data_new.year, data_new.outCitations, data_new.s2Url, data_new.s2PdfUrl, data_new.id, data_new.authors,
		data_new.journalName, data_new.paperAbstract, data_new.inCitations, data_new.pdfUrls, data_new.title, data_new.doi, data_new.sources, data_new.doiUrl, data_new.venue);
}

template<> struct glz::meta<semantic_scholar_author> {
	using value_type			= semantic_scholar_author;
	static constexpr auto value = object("name", &value_type::name, "ids", &value_type::ids);
};

template<> struct glz::meta<semantic_scholar_paper> {
	using value_type			= semantic_scholar_paper;
	static constexpr auto value = object("entities", &value_type::entities, "magId", &value_type::magId, "journalVolume", &value_type::journalVolume, "journalPages",
		&value_type::journalPages, "pmid", &value_type::pmid, "fieldsOfStudy", &value_type::fieldsOfStudy, "year", &value_type::year, "outCitations", &value_type::outCitations,
		"s2Url", &value_type::s2Url, "s2PdfUrl", &value_type::s2PdfUrl, "id", &value_type::id, "authors", &value_type::authors, "journalName", &value_type::journalName,
		"paperAbstract", &value_type::paperAbstract, "inCitations", &value_type::inCitations, "pdfUrls", &value_type::pdfUrls, "title", &value_type::title, "doi", &value_type::doi,
		"sources", &value_type::sources, "doiUrl", &value_type::doiUrl, "venue", &value_type::venue);
};

template<> struct jsonifier::core<semantic_scholar_author> {
	using value_type				 = semantic_scholar_author;
	static constexpr auto parseValue = createValue<&value_type::name, &value_type::ids>();
};

template<> struct jsonifier::core<semantic_scholar_paper> {
	using value_type				 = semantic_scholar_paper;
	static constexpr auto parseValue = createValue<&value_type::entities, &value_type::magId, &value_type::journalVolume, &value_type::journalPages, &value_type::pmid,
		&value_type::fieldsOfStudy, &value_type::year, &value_type::outCitations, &value_type::s2Url, &value_type::s2PdfUrl, &value_type::id, &value_type::authors,
		&value_type::journalName, &value_type::paperAbstract, &value_type::inCitations, &value_type::pdfUrls, &value_type::title, &value_type::doi, &value_type::sources,
		&value_type::doiUrl, &value_type::venue>();
};

struct semantic_scholar_paper_sparse {
	std::optional<int64_t> year;
	std::string id;
	std::string title;
};

using semantic_scholar_sparse_message = std::vector<semantic_scholar_paper_sparse>;

template<tests::document_or_value simdjson_type> inline void get_value(simdjson_type val_new, semantic_scholar_paper_sparse& data_new) {
	simdjson::ondemand::object obj{ tests::get_object(val_new) };
	tests::get_fields_unordered<"year", "id", "title">(obj, data_new.year, data_new.id, data_new.title);
}

template<> struct glz::meta<semantic_scholar_paper_sparse> {
	using value_type			= semantic_scholar_paper_sparse;
	static constexpr auto value = object("year", &value_type::year, "id", &value_type::id, "title", &value_type::title);
};

template<> struct jsonifier::core<semantic_scholar_paper_sparse> {
	using value_type				 = semantic_scholar_paper_sparse;
	static constexpr auto parseValue = createValue<&value_type::year, &value_type::id, &value_type::title>();
};
