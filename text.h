/*
 * File generated from compiled manifest.
 * 
 * Timestamp: 2026-12-01 18:11:36
 * 
 * Do not modify this file.
 */

#ifndef _HEADER_GUARD_TEST_STRING_DATA_H_
#define _HEADER_GUARD_TEST_STRING_DATA_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _HEADER_GUARD_WIND_H_
#include <libwind.h>
#endif

enum TEST_STRING_IDS
{
	TEST_STRING_ID_DESCRIPTION,
	TEST_STRING_ID_TEST,
	TEST_STRING_ID_TITLE,
	TEST_STRING_ID_VERSION,
	TEST_STRING_ID_COUNT
};

wind_stringview_t test_get_stringview(size_t id);

#ifdef __cplusplus
}
#endif

#endif // !_HEADER_GUARD_TEST_STRING_DATA_H_

#ifdef TEST_STRING_DATA_IMPLEMENTATION

static const char* const _test_MAIN_STRING = "This is a description of the text fileNothing to see hereThis is the Title1.0";

static const char* const _TEST_MAIN_STRING_STRING_ARRAY[_TEST_MAIN_STRING_STRING_ID_COUNT] =
{
	[TEST_STRING_ID_DESCRIPTION] = { 0x0, 0x26 }
	[TEST_STRING_ID_TEST] = { 0x26, 0x13 }
	[TEST_STRING_ID_TITLE] = { 0x39, 0x11 }
	[TEST_STRING_ID_VERSION] = { 0x4a, 0x3 }
};

wind_stringview_t test_get_stringview(size_t id)
{
	if (id >= TEST_STRING_ID_COUNT)
	{
		return (wind_stringview_t){ 0x0, 0x0 };
	}

	return TEST_STRING_ARRAY[id];
}

#endif // !TEST_STRING_DATA_IMPLEMENTATION

