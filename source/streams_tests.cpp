/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 Nihilai Collective Corp
 * https://github.com/nihilai-collective/json-performance
 * source/streams_tests.cpp
 */

#include <tests.hpp>

namespace tests {

	test_suite_view streams_test_suite() {
		return test_registry<ndjson_test<"Amazon Cellphones Test", "Amazon Cellphones Test", stream_test<amazon_cellphone_row, false, 1>, 0, false>,
			ndjson_test<"Large Amazon Cellphones Test", "Amazon Cellphones Test", stream_test<amazon_cellphone_row, false, 1>, large_amazon_target_bytes, true>,
			stream_tests<"Stream Formats Small Test", "Stream Formats Small Test", stream_format_record, stream_formats_target_bytes>,
			stream_tests<"Stream Formats Large Test", "Stream Formats Large Test", stream_format_record, stream_formats_target_bytes>>::view();
	}

}
