export module scompiler:constants;

import :common;

namespace SCOMPILER::STRING
{
	export constexpr auto TITLE = "scompiler";
	export constexpr auto VERSION = "1.0.0";

	export constexpr const char* const TIMESTAMP_FORMAT
	{
		"/*\n" \
		" * File generated from compiled manifest.\n" \
		" * \n" \
		" * Timestamp: {}\n" \
		" * \n" \
		" * Do not modify this file.\n" \
		" */\n\n"
	};

	export constexpr const char* const HEADER_GUARD_START_FORMAT
	{
		"#ifndef _HEADER_GUARD_{}_STRING_DATA_H_\n" \
		"#define _HEADER_GUARD_{}_STRING_DATA_H_\n\n" \
		"#ifdef __cplusplus\n"
		"extern \"C\" {{\n"
		"#endif\n\n"
	};

	export constexpr const char* const HEADER_GUARD_END_FORMAT
	{
		"#ifdef __cplusplus\n"
		"}}\n"
		"#endif\n\n"
		"#endif // !_HEADER_GUARD_{}_STRING_DATA_H_\n\n"
	};

	export constexpr const char* const WIND_INCLUDE
	{
		"#ifndef _HEADER_GUARD_WIND_H_\n"
		"#include <libwind.h>\n"
		"#endif\n\n"
	};

	export constexpr const char* const ENUM_DATA_START_FORMAT
	{
		"enum {}_STRING_IDS\n{\n"
	};

	export constexpr const char* const ENUM_DATA_PREFIX_FORMAT
	{
		"{}_STRING_ID_{}"
	};

	export constexpr const char* const ENUM_DATA_COUNT_FORMAT
	{
		"{}_STRING_ID_COUNT"
	};

	export constexpr const char* const ENUM_DATA_END
	{
		"\n};\n\n"
	};

	export constexpr const char* const STRINGVIEW
	{
		"wind_stringview_t"
	};

	export constexpr const char* const GET_STRINGVIEW_DECLARATION_FORMAT
	{
		"{} {}_get_stringview(size_t id);\n\n"
	};


	export constexpr const char* const DEFINITION_START_FORMAT
	{
		"#ifdef {}_STRING_DATA_IMPLEMENTATION\n\n"
	};

	export constexpr const char* const DEFINITION_END_FORMAT
	{
		"#endif // !{}_STRING_DATA_IMPLEMENTATION\n\n"
	};

	export constexpr const char* const STRINGVIEW_MAIN_NAME_FORMAT
	{
		"_{}_MAIN_STRING"
	};

	export constexpr const char* const STRINGVIEW_MAIN_FORMAT
	{
		"static const char* const {} = \"{}\";\n\n"
	};

	export constexpr const char* const STRINGVIEW_ARRAY_START_FORMAT
	{
		"static const size_t {}_STRING_ARRAY[{}_STRING_ID_COUNT][2] =\n{{\n"
	};

	export constexpr const char* const STRINGVIEW_ARRAY_END_FORMAT
	{
		"};\n\n"
	};

	export constexpr const char* const STRINGVIEW_ARRAY_ENTRY_FORMAT
	{
		"\t[{}] = {{ {:#x}, {:#x} }}"
	};



	export constexpr const char* const GET_STRINGVIEW_DEFINITION_FORMAT
	{
		"{0} {1}_get_stringview(size_t id)\n" \
		"{{\n" \
		"\tif (id >= {2}_STRING_ID_COUNT)\n" \
		"\t{{\n" \
		"\t\treturn ({0}){{ 0x0, 0x0 }};\n" \
		"\t}}\n\n" \
		"\treturn ({0})\n"\
		"\t{{\n"\
		"\t\t.m_data = _{2}_MAIN_STRING + {2}_STRING_ARRAY[id][0],\n"\
		"\t\t.m_size = {2}_STRING_ARRAY[id][1]\n"\
		"\t}}; \n" \
		"}}\n\n"
	};
}
