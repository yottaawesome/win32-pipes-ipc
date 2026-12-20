export module ModernWin32:BaseApp;
import std;
import Win32;
import :Error;

export namespace Apps
{
	class BaseApp
	{
	public:
		BaseApp() = default;

		BaseApp(BaseApp&&) = delete;
		auto operator=(BaseApp&&) -> BaseApp & = delete;

	public:
		auto Run(this auto self) -> int
		{
			auto msg = Win32::MSG{};
			while (auto result = Win32::GetMessageW(&msg, nullptr, 0, 0))
			{
				if (result == -1)
				{
					throw Error::Win32Error{ Win32::GetLastError(), "Failed to retrieve window message" };
				}
				else
				{
					Win32::TranslateMessage(&msg);
					Win32::DispatchMessageW(&msg);
				}
			}
			return static_cast<int>(msg.wParam);
		}
	};
}
