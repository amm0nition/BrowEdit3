#ifdef _WIN32
	#include <windows.h> // for warning
#endif
#include "Config.h"
#include <filesystem>
#include <fstream>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <json.hpp>
#include <browedit/BrowEdit.h>
#include <browedit/Map.h>
#include <browedit/Node.h>
#include <browedit/components/Rsw.h>
#include <browedit/util/FileIO.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <glfw/glfw3.h>
#include <glfw/glfw3native.h>
#include <glm/gtc/type_ptr.hpp>
#include <ShlObj_core.h>
#include <magic_enum.hpp>
#include <browedit/HotkeyRegistry.h>

using json = nlohmann::json;

std::string Config::isValid() const
{
	if (ropath == "")
		return "Ro path is empty";

	if (!std::filesystem::exists(util::utf8_to_iso_8859_1(ropath)))
		return "Ro path does not exist";

	if (ropath[ropath.size() - 1] != '\\')
		return "Ro path should end with a \\";

	if (!std::filesystem::exists(util::utf8_to_iso_8859_1(ropath) + "data"))
		return "Please create a data directory in your RO directory";

	if (grfEditorPath != "" && !std::filesystem::exists(util::utf8_to_iso_8859_1(grfEditorPath) + "GrfCL.exe"))
		return "GrfCL.exe not found in grf editor path";
	for (const auto& grf : grfs)
	{
		if (!std::filesystem::exists(util::utf8_to_iso_8859_1(grf)))
			return "Grf " + grf + " does not exist";
		if (grf.substr(std::max(0, (int)grf.size() - 4), 4) != ".grf")
			return "Grf " + grf + " does not end with .grf";
	}
	return "";
}

bool Config::showWindow(BrowEdit* browEdit)
{
	bool close = false;
	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(620, 680), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSizeConstraints(ImVec2(480, 460), ImVec2(1100, 960));

	if (ImGui::Begin("Preferences", 0, ImGuiWindowFlags_NoCollapse))
	{
		std::string error = isValid();
		if (error != "")
		{
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.45f, 0.16f, 0.16f, 0.85f));
			ImGui::BeginChild("##ConfigError", ImVec2(0, ImGui::GetTextLineHeightWithSpacing() + 10.0f), true, ImGuiWindowFlags_NoScrollbar);
			ImGui::TextColored(ImVec4(1.0f, 0.82f, 0.82f, 1.0f), "%s", error.c_str());
			ImGui::EndChild();
			ImGui::PopStyleColor();
			ImGui::Spacing();
		}

		const float footerHeight = ImGui::GetFrameHeightWithSpacing() + 12.0f;
		if (ImGui::BeginChild("##ConfigBody", ImVec2(0, -footerHeight), false))
		{
			if (UnityUI::sectionHeader("Paths & GRF Archives", true))
			{
				ImGui::TextDisabled("RO Path");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 76.0f);
				ImGui::InputText("##RO Path", &ropath);
				ImGui::SameLine();
				if (ImGui::Button("Browse##rodir", ImVec2(70, 0)))
				{
					auto path = util::SelectPathDialog(util::utf8_to_iso_8859_1(ropath));
					if (!path.empty()) ropath = util::iso_8859_1_to_utf8(path);
				}

				ImGui::Spacing();
				ImGui::TextDisabled("GRF Files");
				if (ImGui::BeginListBox("##GRFs", ImVec2(ImGui::GetContentRegionAvail().x, 120)))
				{
					for (int i = 0; i < grfs.size(); i++)
					{
						ImGui::PushID(i);
						ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 210.0f);
						ImGui::InputText("##", &grfs[i]);
						ImGui::SameLine();
						if (ImGui::Button("Browse##grf"))
						{
							std::string initial = util::utf8_to_iso_8859_1(grfs[i]);
							if (initial.find(":") == std::string::npos)
								initial = std::filesystem::current_path().string() + "\\" + initial;

							if (!std::filesystem::is_regular_file(initial))
								initial = "";

							auto path = util::SelectFileDialog(initial, "All\0*.*\0GRF files\0*.grf\0");
							if (!path.empty()) grfs[i] = util::iso_8859_1_to_utf8(path);
						}
						ImGui::SameLine();
						if (ImGui::Button("Up"))
						{
							if (i > 0)
								std::swap(grfs[i], grfs[i - 1]);
						}
						ImGui::SameLine();
						if (ImGui::Button("Down"))
						{
							if (i < grfs.size() - 1)
								std::swap(grfs[i], grfs[i + 1]);
						}
						ImGui::SameLine();
						if (ImGui::Button("Remove"))
						{
							grfs.erase(grfs.begin() + i);
							i--;
							ImGui::PopID();
							continue;
						}
						ImGui::PopID();
					}
					ImGui::EndListBox();
				}
				if (ImGui::Button("Add GRF"))
				{
					grfs.push_back(ropath + "data.grf");
				}
				ImGui::Spacing();
			}

			if (UnityUI::sectionHeader("Viewport & Camera", true))
			{
				ImGui::DragFloat("Field of View", &fov, 0.1f, 1.0f, 180.0f);
				ImGui::DragFloat("Camera Mouse Speed", &cameraMouseSpeed, 0.05f, 0.01f, 3.0f);
				ImGui::Checkbox("Camera Smoothing", &cameraSmoothing);
				ImGui::ColorEdit3("Background Color", glm::value_ptr(backgroundColor));
				ImGui::ColorEdit3("Wall Edit Selection Color", glm::value_ptr(wallEditSelectionColor));
				ImGui::ColorEdit3("Wall Edit Highlight Color", glm::value_ptr(wallEditHighlightColor));
				ImGui::DragFloat2("Object Thumbnail Size", &thumbnailSize.x, 1, 32, 512);
				ImGui::Checkbox("Close Object Picker on Add", &closeObjectWindowOnAdd);
				ImGui::Spacing();
			}

			if (UnityUI::sectionHeader("Toolbar", false))
			{
				ImGui::DragFloat("Button Size", &toolbarButtonSize, 1, 16, 64);
				ImGui::ColorEdit4("Button Tint", &toolbarButtonTint.x);
				ImGui::ColorEdit4("View Buttons", &toolbarButtonsViewOptions.x);
				ImGui::ColorEdit4("Height Edit", &toolbarButtonsHeightEdit.x);
				ImGui::ColorEdit4("Texture Edit", &toolbarButtonsTextureEdit.x);
				ImGui::ColorEdit4("Object Edit", &toolbarButtonsObjectEdit.x);
				ImGui::ColorEdit4("Wall Edit", &toolbarButtonsWallEdit.x);
				ImGui::ColorEdit4("GAT Edit", &toolbarButtonsGatEdit.x);
				ImGui::Spacing();
			}

			if (UnityUI::sectionHeader("Editor & Saving", true))
			{
				std::string editModes = "";
				for (auto e : magic_enum::enum_entries<BrowEdit::EditMode>())
					editModes += std::string(e.second) + '\0';

				ImGui::Combo("Default Edit Mode", &defaultEditMode, editModes.c_str());
				ImGui::Combo("Text Encoding", &encoding, "UTF-8 (Default)\0CP-949 (Korean)\0");
				if (ImGui::IsItemHovered())
					ImGui::SetTooltip("Switch between UTF-8 and CP-949 (Korean) for GRF/file names and search.");
				ImGui::InputInt("Lightmapper Threads", &lightmapperThreadCount);
				if (lightmapperThreadCount < 0)
					lightmapperThreadCount = 0;
				if (lightmapperThreadCount > 50)
					lightmapperThreadCount = 50;

				ImGui::Checkbox("Start Maximized", &startMaximizedWindow);
				ImGui::Checkbox("Create Map Backup on Save", &backup);
				ImGui::Checkbox("Recalculate Quadtree on Save", &recalculateQuadtreeOnSave);
				ImGui::Spacing();
			}

			if (UnityUI::sectionHeader("Grid Snapping", false))
			{
				ImGui::TextDisabled("Translate Grid Sizes");
				if (ImGui::BeginListBox("##TranslateGridSizes", ImVec2(ImGui::GetContentRegionAvail().x, 96)))
				{
					for (int i = 0; i < translateGridSizes.size(); i++)
					{
						ImGui::PushID(i);
						ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 36.0f);
						ImGui::InputFloat("##", &translateGridSizes[i]);
						ImGui::SameLine();
						if (ImGui::Button("-", ImVec2(28, 0)))
						{
							translateGridSizes.erase(translateGridSizes.begin() + i);
							i--;
						}
						ImGui::PopID();
					}
					ImGui::EndListBox();
				}
				if (ImGui::Button("+ Add Translate Size##Translate"))
					translateGridSizes.push_back(1);

				ImGui::Spacing();
				ImGui::TextDisabled("Rotate Grid Sizes");
				if (ImGui::BeginListBox("##RotateGridSizes", ImVec2(ImGui::GetContentRegionAvail().x, 96)))
				{
					for (int i = 0; i < rotateGridSizes.size(); i++)
					{
						ImGui::PushID(i);
						ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 36.0f);
						ImGui::InputFloat("##", &rotateGridSizes[i]);
						ImGui::SameLine();
						if (ImGui::Button("-", ImVec2(28, 0)))
						{
							rotateGridSizes.erase(rotateGridSizes.begin() + i);
							i--;
						}
						ImGui::PopID();
					}
					ImGui::EndListBox();
				}
				if (ImGui::Button("+ Add Rotate Size##Rotate"))
					rotateGridSizes.push_back(1);
				ImGui::Spacing();
			}

			if (UnityUI::sectionHeader("External Tools", false))
			{
				ImGui::TextDisabled("GRF Editor Path");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 76.0f);
				ImGui::InputText("##grfEditorPath", &grfEditorPath);
				ImGui::SameLine();
				if (ImGui::Button("Browse##grfeditor", ImVec2(70, 0)))
				{
					std::string initial = util::utf8_to_iso_8859_1(grfEditorPath);
					if (initial == "")
						initial = "c:\\Program Files (x86)\\GRF Editor\\";

					auto path = util::SelectPathDialog(initial, "Select your GRF editor path (not data)");
					if (!path.empty()) grfEditorPath = util::iso_8859_1_to_utf8(path);
				}

				ImGui::TextDisabled("FFmpeg Path");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 76.0f);
				ImGui::InputText("##ffmpegPath", &ffmpegPath);
				ImGui::SameLine();
				if (ImGui::Button("Browse##ffmpegPath", ImVec2(70, 0)))
				{
					std::string initial = util::utf8_to_iso_8859_1(ffmpegPath);
					if (initial.find(":") == std::string::npos)
						initial = std::filesystem::current_path().string() + "\\" + initial;

					if (!std::filesystem::is_regular_file(initial))
						initial = "";

					auto path = util::SelectFileDialog(initial, "ffmpeg\0ffmpeg.exe\0All Files\0*.*\0");
					if (!path.empty()) ffmpegPath = util::iso_8859_1_to_utf8(path);
				}
				ImGui::Spacing();
			}
		}
		ImGui::EndChild();

		ImGui::Separator();
		ImGui::Spacing();
		const float buttonWidth = 84.0f;
		ImGui::SetCursorPosX(ImGui::GetContentRegionMax().x - (buttonWidth * 2.0f + ImGui::GetStyle().ItemSpacing.x));
		if (ImGui::Button("Save", ImVec2(buttonWidth, 0)))
		{
			if (isValid() == "")
			{
				bool oldCp949 = util::useCp949Encoding;
				bool newCp949 = (encoding == 1);
				bool encodingChanged = (oldCp949 != newCp949);
				util::useCp949Encoding = newCp949;
				save();
				close = true;

				browEdit->windowData.objectWindowSelectedTreeNode = nullptr;
				browEdit->windowData.textureManageWindowSelectedTreeNode = nullptr;
				setupFileIO();

				if (encodingChanged)
				{
					auto reencodeString = [&](std::string& s)
					{
						if (s.empty())
							return;
						util::useCp949Encoding = oldCp949;
						std::string raw = util::utf8_to_iso_8859_1(s);
						util::useCp949Encoding = newCp949;
						s = util::iso_8859_1_to_utf8(raw);
					};

					auto reencodeNode = [&](Node* n, Node* root)
					{
						if (n != root)
							reencodeString(n->name);
						if (auto m = n->getComponent<RswModel>())
						{
							reencodeString(m->fileName);
							reencodeString(m->objectName);
						}
						if (auto snd = n->getComponent<RswSound>())
							reencodeString(snd->fileName);
						if (auto lub = n->getComponent<LubEffect>())
							reencodeString(lub->texture);
						if (auto lubW = n->getComponent<LubWindEffect>())
							reencodeString(lubW->texture);
						if (auto str = n->getComponent<StrEffect>())
							reencodeString(str->str);
					};

					for (auto* map : browEdit->maps)
					{
						if (!map || !map->rootNode)
							continue;
						map->rootNode->traverse([&](Node* n) {
							reencodeNode(n, map->rootNode);
						});
					}
					for (auto& pair : browEdit->newNodes)
					{
						if (pair.first)
							pair.first->traverse([&](Node* n) {
								reencodeNode(n, nullptr);
							});
					}

					browEdit->tagListReverse.clear();
					for (auto& tag : browEdit->tagList)
						for (const auto& t : tag.second)
							browEdit->tagListReverse[util::tolower(util::utf8_to_iso_8859_1(t))].push_back(util::utf8_to_iso_8859_1(tag.first));
				}
			}
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(buttonWidth, 0)))
		{
			browEdit->configBegin();
			if (isValid() == "")
			{
				close = true;
				browEdit->windowData.objectWindowSelectedTreeNode = nullptr;
			}
		}
	}
	ImGui::End();

	return close;
}

void Config::save()
{
	json configJson = *this;
	std::ofstream configFile("config.json");
	configFile << std::setw(2) << configJson;
}

void Config::setupFileIO()
{
	util::FileIO::begin();
	util::FileIO::addDirectory(".\\");
	util::FileIO::addDirectory(util::utf8_to_iso_8859_1(ropath));
	for (const auto& grf : grfs)
		util::FileIO::addGrf(util::utf8_to_iso_8859_1(grf));
	util::FileIO::end();
}


void Config::setStyle()
{
	UnityUI::applyTheme();
}

void Config::defaultHotkeys()
{
	hotkeys.clear();
	std::ifstream in("data\\defaulthotkeys.json");
	if (!in.is_open())
	{
		std::cout << "Warning, data folder is not found. Please use a proper browedit3 distribution, don't try to compile it yourself if you don't know what you're doing" << std::endl;
		MessageBox(NULL, "Warning, data folder is not found. Please use a proper browedit3 distribution, don't try to compile it yourself if you don't know what you're doing", "Warning, improper use detected", MB_OK);
		exit(0);
	}
	json j;
	in >> j;

	HotkeyRegistry::defaultHotkeys = j.get< std::map<std::string, Hotkey>>();
	hotkeys = HotkeyRegistry::defaultHotkeys;
}