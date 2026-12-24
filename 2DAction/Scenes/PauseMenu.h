#pragma once

enum class PauseResult
{
	None,
	Resume,
	Retry,
	Title
};

class PauseMenu
{
public:
	void Initialize();
	void Update();
	void Render() const;

	PauseResult GetResult() const { return m_result; }
	void Reset();

private:
	int m_cursor = 0;
	static constexpr int MENU_ITEM_COUNT =6;
	PauseResult m_result = PauseResult::None;
	bool m_showControls = false;
};