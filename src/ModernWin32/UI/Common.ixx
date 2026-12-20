export module ModernWin32:UI.Common;

export namespace  UI
{
	[[nodiscard]]
	constexpr auto NextControlId() noexcept -> unsigned
	{
		static auto nextId = 1u;
		return nextId++;
	}
}