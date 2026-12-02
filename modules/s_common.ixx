export module scompiler:common;

export import allegro;
export import wind;
export import wind.json_addon;
export import std;

namespace scompiler
{
	export struct data_t
	{
		wind::string_t m_prefix;
		ALLEGRO::FILE m_file;
		wind::json_t m_json;
	};
}
