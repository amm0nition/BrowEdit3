#include <browedit/BrowEdit.h>
#include <magic_enum.hpp>
#include <browedit/HotkeyRegistry.h>
#include <misc/cpp/imgui_stdlib.h>
#include <fstream>



void BrowEdit::showHotkeyEditorWindow()
{
	ImGui::SetNextWindowSize(ImVec2(580, 640), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSizeConstraints(ImVec2(460, 420), ImVec2(1050, 920));
	bool* pOpen = UnityUI::isWindowDocked("Hotkey Editor") ? nullptr : &windowData.hotkeyEditWindowVisible;
	if (ImGui::Begin("Hotkey Editor", pOpen))
	{
		static std::string filter = "";
		ImGui::TextDisabled("Filter");
		ImGui::SameLine();
		ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
		ImGui::InputText("##HotkeyFilter", &filter);
		std::transform(filter.begin(), filter.end(), filter.begin(), ::tolower);

		ImGui::Spacing();
		const float footerHeight = ImGui::GetFrameHeightWithSpacing() + 12.0f;
		if (ImGui::BeginChild("##HotkeyList", ImVec2(0, -footerHeight), true))
		{
			std::string lastCat = "";
			bool catOpen = true;
			for (auto& hotkeyEnum : magic_enum::enum_entries<HotkeyAction>())
			{
				std::string strHotkey = std::string(hotkeyEnum.second);
				if (filter != "")
				{
					std::string lower = strHotkey;
					std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
					if (lower.find(filter) == std::string::npos)
						continue;
				}

				std::string cat = "General";
				auto title = strHotkey;
				if (strHotkey.find("_") != std::string::npos)
				{
					cat = strHotkey.substr(0, strHotkey.find("_"));
					title = strHotkey.substr(strHotkey.find("_") + 1);
				}

				if (cat != lastCat)
				{
					catOpen = UnityUI::sectionHeader(cat.c_str(), true);
					lastCat = cat;
				}
				if (!catOpen)
					continue;

				ImGui::PushID(strHotkey.c_str());
				std::string tooltip = "Default: " + HotkeyRegistry::defaultHotkeys[strHotkey].toString();
				Hotkey hotkey;
				if (windowData.hotkeys.find(strHotkey) != windowData.hotkeys.end())
					hotkey = windowData.hotkeys[strHotkey];

				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.48f);
				if (hotkeyInputBox(title.c_str(), hotkey))
					windowData.hotkeys[strHotkey] = hotkey;
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("%s", tooltip.c_str());
				ImGui::SameLine();
				if (ImGui::Button("Clear", ImVec2(56, 0)))
				{
					windowData.hotkeys[strHotkey].keyCode = 0;
					windowData.hotkeys[strHotkey].modifiers = 0;
				}
				ImGui::PopID();
			}
		}
		ImGui::EndChild();

		ImGui::Separator();
		ImGui::Spacing();
		if (ImGui::Button("Export Defaults"))
		{
			HotkeyRegistry::defaultHotkeys = windowData.hotkeys;
			json j = HotkeyRegistry::defaultHotkeys;
			std::ofstream out("data\\defaulthotkeys.json");
			out << j;
		}
		ImGui::SameLine();
		if (ImGui::Button("Reset Defaults"))
			windowData.hotkeys = HotkeyRegistry::defaultHotkeys;

		const float buttonWidth = 80.0f;
		ImGui::SameLine(ImGui::GetContentRegionMax().x - (buttonWidth * 2.0f + ImGui::GetStyle().ItemSpacing.x));
		if (ImGui::Button("Save", ImVec2(buttonWidth, 0)))
		{
			config.hotkeys = windowData.hotkeys;
			HotkeyRegistry::init(config.hotkeys);
			config.save();
			windowData.hotkeyEditWindowVisible = false;
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(buttonWidth, 0)))
		{
			windowData.hotkeyEditWindowVisible = false;
		}
	}
	ImGui::End();
}