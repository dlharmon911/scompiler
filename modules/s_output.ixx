export module scompiler:output;

import :common;
import :constants;

namespace scompiler
{
	static auto make_str_timestamp() -> std::string
	{
		auto t = std::time(nullptr);
		std::tm tm;
		auto err = localtime_s(&tm, &t);
		if (err != 0)
		{
			// Handle error
			return "";
		}
		std::ostringstream stream;
		stream << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");

		return stream.str();
	}

	static auto cstr_to_upper(const char* str) -> std::string
	{
		std::string upper_str;
		for (const auto& ch : std::string(str))
		{
			int32_t c = static_cast<int32_t>(ch);
			if (c >= 'a' && c <= 'z')
			{
				c = std::toupper(c);
			}
			upper_str += static_cast<char>(c);
		}
		return upper_str;
	}

	static auto cstr_to_lower(const char* str) -> std::string
	{
		std::string lower_str;
		for (const auto& ch : std::string(str))
		{
			int32_t c = static_cast<int32_t>(ch);
			if (c >= 'A' && c <= 'Z')
			{
				c = std::tolower(c);
			}
			lower_str += static_cast<char>(c);
		}
		return lower_str;
	}



	static auto output_str(ALLEGRO::FILE& file, const std::string& str) -> std::int32_t
	{
		if (!file)
		{
			std::cerr << "Error: Invalid file handle" << std::endl;
			return -1;
		}

		if (str.empty())
		{
			std::cerr << "Error: Empty string" << std::endl;
			return -1;
		}

		for (const auto& ch : str)
		{
			al::fputc(file, static_cast<std::int32_t>(ch));
		}

		return 0;
	}

	static auto output_sv(ALLEGRO::FILE& file, const std::string_view& view) -> std::int32_t
	{
		if (!file)
		{
			std::cerr << "Error: Invalid file handle" << std::endl;
			return -1;
		}

		if (view.size() == 0)
		{
			std::cerr << "Error: Empty string view" << std::endl;
			return - 1;
		}

		for (auto ch : view)
		{
			al::fputc(file, static_cast<std::int32_t>(ch));
		}

		return 0;
	}

	static auto make_str_uint(std::uint32_t num) -> std::string
	{
		return std::format("{:#x}", num);
	}

	static auto output_enum_data(ALLEGRO::FILE& file, const std::string& prefix, const wind::json::object_t& obj) -> std::int32_t
	{
		output_str(file, std::format("enum {}_STRING_IDS\n{{\n", prefix));

		for (const auto& [key, val] : obj)
		{
			al::fputc(file, '\t');

			auto type{ val.get_type() };
			if (type != WIND::JSON::TYPE::STRING)
			{
				std::cerr << "Error: JSON value must be a string" << std::endl;
				return -1;
			}

			std::string key_upper{ cstr_to_upper(key.c_str()) };
			output_str(file, std::format(SCOMPILER::STRING::ENUM_DATA_PREFIX_FORMAT, prefix, key_upper));

			output_sv(file, ",\n");
		}

		al::fputc(file, '\t');

		output_sv(file, std::format(SCOMPILER::STRING::ENUM_DATA_COUNT_FORMAT, prefix));

		output_sv(file, SCOMPILER::STRING::ENUM_DATA_END);

		return 0;
	}

	static auto output_declaration(ALLEGRO::FILE& file, const char* prefix, const wind::json::object_t& obj)
	{
		std::string upper_prefix = cstr_to_upper(prefix);
		std::string lower_prefix = cstr_to_lower(prefix);
		std::string outstr;

		outstr = std::format(SCOMPILER::STRING::TIMESTAMP_FORMAT, make_str_timestamp());
		output_str(file, outstr);

		outstr = std::format(SCOMPILER::STRING::HEADER_GUARD_START_FORMAT, upper_prefix, upper_prefix);
		output_str(file, outstr);

		outstr = SCOMPILER::STRING::WIND_INCLUDE;
		output_str(file, outstr);

		output_enum_data(file, upper_prefix, obj);

		outstr = std::format(SCOMPILER::STRING::GET_STRINGVIEW_DECLARATION_FORMAT, SCOMPILER::STRING::STRINGVIEW, lower_prefix);
		output_str(file, outstr);

		outstr = std::format(SCOMPILER::STRING::HEADER_GUARD_END_FORMAT, upper_prefix);
		output_str(file, outstr);
	}

	static auto output_string_data(ALLEGRO::FILE& file, const std::string& prefix, const wind::json::object_t& obj) -> std::int32_t
	{
		std::string text{ "" };
		size_t size{ 0 };

		std::string name{ std::format(SCOMPILER::STRING::STRINGVIEW_MAIN_NAME_FORMAT, prefix) };

		for (const auto& [key, val] : obj)
		{
			auto type{ val.get_type() };
			if (type != WIND::JSON::TYPE::STRING)
			{
				std::cerr << "Error: JSON value must be a string" << std::endl;
				return -1;
			}

			const wind::string_t& str_val{ val.get_as_string() };

			for (const auto& ch : str_val)
			{
				if (ch == '"')
				{
					text.append("\\\"");
				}
				else if (ch == '\\')
				{
					text.append("\\\\");
				}
				else
				{
					text.append(1, ch);
				}
			}
			size += str_val.length();
		}

		std::string outstr{ std::format(SCOMPILER::STRING::STRINGVIEW_MAIN_FORMAT, name, text) };
		output_str(file, outstr);

		return 0;
	}

	static auto output_string_array(ALLEGRO::FILE& file, const std::string& prefix, const wind::json::object_t& obj) -> std::int32_t
	{
		std::string outstr{ std::format(SCOMPILER::STRING::STRINGVIEW_ARRAY_START_FORMAT, prefix, prefix) };
		output_str(file, outstr);
		size_t offset{ 0 };
		size_t index{ 0 };
		size_t count{ obj.size() };

		for (const auto& [key, val] : obj)
		{
			auto type{ val.get_type() };
			if (type != WIND::JSON::TYPE::STRING)
			{
				std::cerr << "Error: JSON value must be a string" << std::endl;
				return -1;
			}

			const wind::string_t& str_val{ val.get_as_string() };
			std::string key_upper{ cstr_to_upper(key.c_str()) };
			size_t strlen{ str_val.length() };

			std::string idname =  std::format(SCOMPILER::STRING::ENUM_DATA_PREFIX_FORMAT, prefix, key_upper);

			outstr = std::format(SCOMPILER::STRING::STRINGVIEW_ARRAY_ENTRY_FORMAT, idname, offset, strlen);
			offset += strlen;

			++index;

			if (index < count)
			{
				outstr.push_back(','); 
			}

			outstr.push_back('\n');

			output_str(file, outstr);
		}
		outstr = SCOMPILER::STRING::STRINGVIEW_ARRAY_END_FORMAT;
		output_str(file, outstr);
		return 0;
	}

	static auto output_definition(ALLEGRO::FILE& file, const char* prefix, const wind::json::object_t& obj)
	{
		std::string upper_prefix = cstr_to_upper(prefix);
		std::string lower_prefix = cstr_to_lower(prefix);
		std::string outstr;

		outstr = std::format(SCOMPILER::STRING::DEFINITION_START_FORMAT, upper_prefix);
		output_str(file, outstr);

		output_string_data(file, upper_prefix, obj);
		output_string_array(file, upper_prefix, obj);

		outstr = std::format(SCOMPILER::STRING::GET_STRINGVIEW_DEFINITION_FORMAT, SCOMPILER::STRING::STRINGVIEW, lower_prefix, upper_prefix);
		output_str(file, outstr);

		outstr = std::format(SCOMPILER::STRING::DEFINITION_END_FORMAT, upper_prefix);
		output_str(file, outstr);
	}

	export auto output(ALLEGRO::FILE& file, const char* prefix, const wind::json::object_t& obj) -> std::int32_t
	{
		output_declaration(file, prefix, obj);
		output_definition(file, prefix, obj);

		return 0;
	}
}
