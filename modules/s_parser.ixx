export module scompiler:parser;

import :common;
import :constants;
import :output;

namespace scompiler
{
	static auto usage() -> void
	{
		std::cout << "Usage: " << SCOMPILER::STRING::TITLE << " [options]" << std::endl;
		std::cout << "Options:" << std::endl;
		std::cout << "  -h, --help    Show this help message" << std::endl;
		std::cout << "  -v, --version Show version information" << std::endl;
	}

	export auto shutdown() -> void
	{
		if (al::is_system_installed())
		{
			al::uninstall_system();
		}
	}

	// scompiler.exe prefix json_file
	export auto parse(std::span<const std::string_view> args) -> std::int32_t
	{
		data_t data
		{
			.m_prefix = "",
			.m_file = nullptr,
			.m_json = wind::json_t{}
		};
		size_t arg_count{ args.size() };
		wind::string_t input_filename{ "" };
		wind::string_t output_filename{ "output.h" };

		if (arg_count < 3)
		{
			usage();
			return 0;
		}

		if (!al::init())
		{
			return -1;
		}

		for (size_t i{ 1 }; i < arg_count; ++i)
		{
			std::string_view arg{ args[i] };

			if (arg == "-h" || arg == "--help")
			{
				usage();
				return 0;
			}
			else if (arg == "-v" || arg == "--version")
			{
				std::cout << SCOMPILER::STRING::TITLE << " version " << SCOMPILER::STRING::VERSION << std::endl;
				return 0;
			}
			else if (arg == "-o")
			{
				if (i + 1 >= arg_count)
				{
					std::cerr << "Error: Missing output file after -o" << std::endl;
					return -1;
				}

				output_filename = args[i + 1];
				i += 1;
			}
		}
	
		std::string_view prefix{ args[1] };
		for (auto ch : prefix)
		{
			if (!std::isalnum(ch) && ch != '_')
			{
				std::cerr << "Error: Prefix must be alphanumeric or underscore" << std::endl;
				return -1;
			}

			if (ch >= 'a' && ch <= 'z')
			{
				ch = std::toupper(ch);
			}

			data.m_prefix += ch;
		}

		data.m_file = al::fopen(output_filename.c_str(), "wb");
		if (!data.m_file)
		{
			std::cerr << "Error: Failed to open output file: " << output_filename << std::endl;
			return -1;
		}

		input_filename = args[2];

		if (!al::filename_exists(input_filename.c_str()))
		{
			std::cerr << "Error: JSON file does not exist: " << input_filename << std::endl;
			return -1;
		}

		if (wind::json::load(data.m_json, input_filename) < 0)
		{
			std::cerr << "Error: Failed to load JSON file: " << input_filename << std::endl;
			return -1;
		}

		auto type{ data.m_json.get_type() };
		if (type != WIND::JSON::TYPE::OBJECT)
		{
			std::cerr << "Error: JSON file must be an object" << std::endl;
			return -1;
		}

		const auto& obj{ data.m_json.get_as_object() };
		size_t count{ obj.size() };
		if (count == 0)
		{
			std::cerr << "Error: JSON object is empty" << std::endl;
			return -1;
		}

		if (count > 1)
		{
			std::cerr << "Error: JSON object must contain only one key-value pair" << std::endl;
			return -1;
		}

		auto it{ obj.begin() };
		if (it->first != "text")
		{
			std::cerr << "Error: JSON object must contain the key 'text'" << std::endl;
			return -1;
		}

		auto value{ it->second };
		const wind::json::object_t& text_obj{ value.get_as_object() };

		if (output(data.m_file, data.m_prefix.c_str(), text_obj) < 0)
		{
			std::cerr << "Error: Failed to process JSON object" << std::endl;
			return -1;
		}

		data.m_file.reset();
		data.m_json.clear();
		data.m_prefix.clear();

		return 0;
	}
}
