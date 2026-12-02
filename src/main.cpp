import scompiler;
import std;

std::int32_t main(std::int32_t argc, char** argv)
{
	std::vector<std::string_view> argViews;
	argViews.reserve(static_cast<size_t>(argc));

	for (int i = 0; i < argc; ++i) 
	{
		argViews.emplace_back(argv[i] ? argv[i] : "");
	}

	std::span<const std::string_view> args{argViews};

	int32_t result = scompiler::parse(args);

	scompiler::shutdown();

	return result;
}
