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
	int64_t year;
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

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_author& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field(obj, "name", data_new.name);
	tests::get_field(obj, "ids", data_new.ids);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_paper& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "entities", data_new.entities);
	tests::get_field_unordered(obj, "magId", data_new.magId);
	tests::get_field_unordered(obj, "journalVolume", data_new.journalVolume);
	tests::get_field_unordered(obj, "journalPages", data_new.journalPages);
	tests::get_field_unordered(obj, "pmid", data_new.pmid);
	tests::get_field_unordered(obj, "fieldsOfStudy", data_new.fieldsOfStudy);
	tests::get_field_unordered(obj, "year", data_new.year);
	tests::get_field_unordered(obj, "outCitations", data_new.outCitations);
	tests::get_field_unordered(obj, "s2Url", data_new.s2Url);
	tests::get_field_unordered(obj, "s2PdfUrl", data_new.s2PdfUrl);
	tests::get_field_unordered(obj, "id", data_new.id);
	tests::get_field_unordered(obj, "authors", data_new.authors);
	tests::get_field_unordered(obj, "journalName", data_new.journalName);
	tests::get_field_unordered(obj, "paperAbstract", data_new.paperAbstract);
	tests::get_field_unordered(obj, "inCitations", data_new.inCitations);
	tests::get_field_unordered(obj, "pdfUrls", data_new.pdfUrls);
	tests::get_field_unordered(obj, "title", data_new.title);
	tests::get_field_unordered(obj, "doi", data_new.doi);
	tests::get_field_unordered(obj, "sources", data_new.sources);
	tests::get_field_unordered(obj, "doiUrl", data_new.doiUrl);
	tests::get_field_unordered(obj, "venue", data_new.venue);
}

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

struct semantic_scholar_author_reverse {
	std::vector<std::string> ids;
	std::string name;
};

struct semantic_scholar_paper_reverse {
	std::string venue;
	std::string doiUrl;
	std::vector<std::string> sources;
	std::string doi;
	std::string title;
	std::vector<std::string> pdfUrls;
	std::vector<std::string> inCitations;
	std::string paperAbstract;
	std::string journalName;
	std::vector<semantic_scholar_author_reverse> authors;
	std::string id;
	std::string s2PdfUrl;
	std::string s2Url;
	std::vector<std::string> outCitations;
	int64_t year;
	std::vector<std::string> fieldsOfStudy;
	std::string pmid;
	std::string journalPages;
	std::string journalVolume;
	std::string magId;
	std::vector<std::string> entities;
};

using semantic_scholar_message_reverse = std::vector<semantic_scholar_paper_reverse>;

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_author_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "ids", data_new.ids);
	tests::get_field_unordered(obj, "name", data_new.name);
}

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_paper_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "venue", data_new.venue);
	tests::get_field_unordered(obj, "doiUrl", data_new.doiUrl);
	tests::get_field_unordered(obj, "sources", data_new.sources);
	tests::get_field_unordered(obj, "doi", data_new.doi);
	tests::get_field_unordered(obj, "title", data_new.title);
	tests::get_field_unordered(obj, "pdfUrls", data_new.pdfUrls);
	tests::get_field_unordered(obj, "inCitations", data_new.inCitations);
	tests::get_field_unordered(obj, "paperAbstract", data_new.paperAbstract);
	tests::get_field_unordered(obj, "journalName", data_new.journalName);
	tests::get_field_unordered(obj, "authors", data_new.authors);
	tests::get_field_unordered(obj, "id", data_new.id);
	tests::get_field_unordered(obj, "s2PdfUrl", data_new.s2PdfUrl);
	tests::get_field_unordered(obj, "s2Url", data_new.s2Url);
	tests::get_field_unordered(obj, "outCitations", data_new.outCitations);
	tests::get_field_unordered(obj, "year", data_new.year);
	tests::get_field_unordered(obj, "fieldsOfStudy", data_new.fieldsOfStudy);
	tests::get_field_unordered(obj, "pmid", data_new.pmid);
	tests::get_field_unordered(obj, "journalPages", data_new.journalPages);
	tests::get_field_unordered(obj, "journalVolume", data_new.journalVolume);
	tests::get_field_unordered(obj, "magId", data_new.magId);
	tests::get_field_unordered(obj, "entities", data_new.entities);
}

template<> struct jsonifier::core<semantic_scholar_author_reverse> {
	using value_type				 = semantic_scholar_author_reverse;
	static constexpr auto parseValue = createValue<&value_type::ids, &value_type::name>();
};

template<> struct jsonifier::core<semantic_scholar_paper_reverse> {
	using value_type = semantic_scholar_paper_reverse;
	static constexpr auto parseValue =
		createValue<&value_type::venue, &value_type::doiUrl, &value_type::sources, &value_type::doi, &value_type::title, &value_type::pdfUrls, &value_type::inCitations,
			&value_type::paperAbstract, &value_type::journalName, &value_type::authors, &value_type::id, &value_type::s2PdfUrl, &value_type::s2Url, &value_type::outCitations,
			&value_type::year, &value_type::fieldsOfStudy, &value_type::pmid, &value_type::journalPages, &value_type::journalVolume, &value_type::magId, &value_type::entities>();
};

struct semantic_scholar_paper_sparse {
	int64_t year;
	std::string id;
	std::string title;
};

using semantic_scholar_sparse_message = std::vector<semantic_scholar_paper_sparse>;

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_paper_sparse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "year", data_new.year);
	tests::get_field_unordered(obj, "id", data_new.id);
	tests::get_field_unordered(obj, "title", data_new.title);
}

template<> struct jsonifier::core<semantic_scholar_paper_sparse> {
	using value_type				 = semantic_scholar_paper_sparse;
	static constexpr auto parseValue = createValue<&value_type::year, &value_type::id, &value_type::title>();
};

struct semantic_scholar_paper_sparse_reverse {
	std::string title;
	std::string id;
	int64_t year;
};

using semantic_scholar_sparse_message_reverse = std::vector<semantic_scholar_paper_sparse_reverse>;

template<tests::document_or_value doc_or_v_type> inline void get_value(doc_or_v_type val_new, semantic_scholar_paper_sparse_reverse& data_new) {
	auto obj{ tests::get_object(val_new) };
	tests::get_field_unordered(obj, "title", data_new.title);
	tests::get_field_unordered(obj, "id", data_new.id);
	tests::get_field_unordered(obj, "year", data_new.year);
}

template<> struct jsonifier::core<semantic_scholar_paper_sparse_reverse> {
	using value_type				 = semantic_scholar_paper_sparse_reverse;
	static constexpr auto parseValue = createValue<&value_type::title, &value_type::id, &value_type::year>();
};