export module ModernWin32:Util.Functions;
import std;
import Win32;
import :Error;

export namespace Util
{
	auto GetCurrentExecutablePath() -> std::wstring
	{
		auto path = std::wstring{ 512, '\0' };
		while (true)
		{
			auto size = Win32::GetModuleFileNameW(nullptr, path.data(), static_cast<Win32::DWORD>(path.size()));
			auto lastError = Win32::GetLastError();
			if (lastError == Win32::SystemCodes::NoError)
			{
				path.resize(size);
				return path;
			}
			else if (lastError == Win32::SystemCodes::InsufficientBuffer)
			{
				path.resize(path.size() * 2);
			}
			else
			{
				throw Error::Win32Error{ lastError, "Cannot get current executable path" };
			}
		}
	}

	[[nodiscard]] 
	constexpr auto StringToInt(std::string_view sv, int base = 10) noexcept -> std::optional<int>
	 {
		auto value = int{};
		auto first = sv.data();
		auto last = sv.data() + sv.size();

		auto [ptr, ec] = std::from_chars(first, last, value, base);

		// Ensure no error occurred AND the entire string_view was consumed
		if (ec == std::errc{} and ptr == last)
			return value;
		return std::nullopt;
	}
}

namespace
{
	static_assert(
		[] -> bool 
		{
			auto s = std::string_view{ "123" };
			auto value = Util::StringToInt(s);
			if (value != 123)
				throw "StringToInt(): expected 123";

			return true;
		}());
}
