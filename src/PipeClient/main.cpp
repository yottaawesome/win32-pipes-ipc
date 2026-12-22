import ModernWin32;

auto wWinMain(Win32::HINSTANCE, Win32::HINSTANCE, Win32::LPWSTR, int) -> int
try
{
	auto args = 
		[] -> std::vector<std::wstring>
		{
			auto argc = 0;
			auto argv = Win32::CommandLineToArgvW(Win32::GetCommandLineW(), &argc);
			if (not argv)
				throw Error::RuntimeError{ "Failed to parse command line arguments" };
			auto ptr = Raii::LocalAllocUniquePtr{ argv };
			if (argc < 2)
				throw Error::RuntimeError{ "Expected at least one argument" };
			auto args = std::vector<std::wstring>{argv, argv + argc};
			return args;
		}();

	std::from_chars<int>(args.at(1)); // Validate the first argument is a number, but we don't actually use it yet.

	// TODO: not yet implemented, the pipe roundtrip testing is currently done in
	// PipeProtocol, but will the client-side of it will be moved here eventually.

	return 0;
}
catch (const std::exception& ex)
{
	Win32::MessageBoxA(nullptr, ex.what(), "Error", Win32::MessageBoxFlags::Ok | Win32::MessageBoxFlags::IconError);
	return 1;
}