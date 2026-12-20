import PipeProtocol;
import std;
import Win32;

auto wWinMain(Win32::HINSTANCE, Win32::HINSTANCE, Win32::LPWSTR, int) -> int
try
{
	return PipeProtocol::MainApp{}.Run();
}
catch (const std::exception&)
{
	return -1;
}