#include <browedit/BrowEdit.h>
#include <browedit/util/ResourceManager.h>
#include <browedit/gl/Texture.h>
#include <browedit/Map.h>
#include <browedit/Node.h>
#include <browedit/components/Gnd.h>
#include <browedit/components/GndRenderer.h>
#include <browedit/actions/GndTextureActions.h>
#include <misc/cpp/imgui_stdlib.h>
#include <imgui_internal.h>
#include <algorithm>


void BrowEdit::showTextureManageWindow()
{
	if (!windowData.textureManageWindowVisible)
		return;
	ImGui::SetNextWindowSizeConstraints(ImVec2(420, 200), ImVec2(FLT_MAX, FLT_MAX));
	bool* pOpen = UnityUI::isWindowDocked("Texture Picker") ? nullptr : &windowData.textureManageWindowVisible;
	if (!ImGui::Begin("Texture Picker", pOpen))
	{
		ImGui::End();
		return;
	}

	static std::string tagFilter;
	const float rescanBtnW = 135.0f;
	const float clearBtnW = tagFilter.empty() ? 0.0f : (ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.x);
	const float searchWidth = std::max(80.0f, ImGui::GetContentRegionAvail().x - rescanBtnW - ImGui::GetStyle().ItemSpacing.x - clearBtnW);

	ImGui::SetNextItemWidth(searchWidth);
	ImGui::InputTextWithHint("##TextureFilter", "Search textures or tags...", &tagFilter);
	if (!tagFilter.empty())
	{
		ImGui::SameLine();
		if (ImGui::Button("X##ClearTexFilter", ImVec2(ImGui::GetFrameHeight(), 0)))
			tagFilter.clear();
	}
	ImGui::SameLine();
	if (ImGui::Button("Rescan map filters", ImVec2(rescanBtnW, 0)))
	{
	}

	const float footerHeight = ImGui::GetTextLineHeight() + 8.0f;
	const float bodyHeight = ImGui::GetContentRegionAvail().y - footerHeight - 4.0f;

	std::function<void(util::FileIO::Node*)> buildTreeNodes;
	buildTreeNodes = [&](util::FileIO::Node* node)
	{
		for (auto f : node->directories)
		{
			int flags = ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;
			if (f.second->directories.size() == 0)
				flags |= ImGuiTreeNodeFlags_Bullet;
			if (f.second == windowData.textureManageWindowSelectedTreeNode)
				flags |= ImGuiTreeNodeFlags_Selected;

			if (ImGui::TreeNodeEx(f.second->name.c_str(), flags))
			{
				buildTreeNodes(f.second);
				ImGui::TreePop();
			}
			if (ImGui::IsItemClicked())
				windowData.textureManageWindowSelectedTreeNode = f.second;
		}
	};

	ImGui::BeginChild("left pane", ImVec2(220, bodyHeight), true);

	auto startTree = [&](const char* nodeName, const std::string& path)
	{
		auto root = util::FileIO::directoryNode(path);
		if (!root)
			return;
		if (ImGui::TreeNodeEx(nodeName, ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth))
		{
			if (ImGui::IsItemClicked())
				windowData.textureManageWindowSelectedTreeNode = root;
			buildTreeNodes(root);
			ImGui::TreePop();
		}
		else if (ImGui::IsItemClicked())
			windowData.textureManageWindowSelectedTreeNode = root;
	};
	startTree("Textures", "data\\texture\\");
	ImGui::EndChild();
	ImGui::SameLine();

	const float tileSize = std::clamp(config.thumbnailSize.x, 32.0f, 256.0f);
	const bool isListView = tileSize <= 48.0f;

	auto resolvePath = [&](const std::string& file, bool fullPath) -> std::string
	{
		std::string path = util::utf8_to_iso_8859_1(file);
		if (!fullPath)
		{
			auto n = windowData.textureManageWindowSelectedTreeNode;
			while (n)
			{
				if (n->name != "")
					path = util::utf8_to_iso_8859_1(n->name) + "\\" + path;
				n = n->parent;
			}
		}
		return path;
	};

	auto getTexture = [&](const std::string& path) -> ImTextureID
	{
		if (windowData.textureManageWindowCache.find(path) == windowData.textureManageWindowCache.end())
		{
			auto texture = util::ResourceManager<gl::Texture>::load(path);
			if (texture->loaded)
				texture->setWrapMode(GL_CLAMP_TO_EDGE);
			windowData.textureManageWindowCache[path] = texture;
		}
		if (windowData.textureManageWindowCache[path]->loaded)
			return (ImTextureID)(long long)windowData.textureManageWindowCache[path]->id();
		return 0;
	};

	auto addOrSelectTexture = [&](const std::string& path)
	{
		if (!activeMapView || path.size() <= 13)
			return;
		auto gnd = activeMapView->map->rootNode->getComponent<Gnd>();
		std::string tex = path.substr(13); // remove "data\texture\"
		bool found = false;
		for (auto i = 0; i < gnd->textures.size(); i++)
		{
			if (gnd->textures[i]->file == tex)
			{
				found = true;
				activeMapView->textureSelected = i;
			}
		}
		if (!found)
			activeMapView->map->doAction(new GndTextureAddAction(tex), this);
	};

	auto drawContextMenu = [&](const std::string& path)
	{
		if (ImGui::CollapsingHeader("Actions", ImGuiTreeNodeFlags_DefaultOpen))
		{
			if (ImGui::Button("Replace selected Texture") && activeMapView && path.size() > 13)
			{
				auto gnd = activeMapView->map->rootNode->getComponent<Gnd>();
				auto gndRenderer = activeMapView->map->rootNode->getComponent<GndRenderer>();
				std::string tex = path.substr(13); // remove "data\texture\"

				bool found = false;
				for (auto i = 0; i < gnd->textures.size(); i++)
				{
					if (gnd->textures[i]->file == tex)
					{
						found = true;
						for (auto tile : gnd->tiles)
						{
							if (tile->textureIndex == activeMapView->textureSelected)
								tile->textureIndex = i;
						}
						gnd->textures.erase(gnd->textures.begin() + activeMapView->textureSelected);
						util::ResourceManager<gl::Texture>::unload(gndRenderer->textures[activeMapView->textureSelected]);
						gndRenderer->textures.erase(gndRenderer->textures.begin() + activeMapView->textureSelected);
						for (auto tile : gnd->tiles)
						{
							if (tile->textureIndex > activeMapView->textureSelected)
								tile->textureIndex--;
						}
						gndRenderer->setChunksDirty();
					}
				}
				if (!found)
					activeMapView->map->doAction(new GndTextureChangeAction(activeMapView->textureSelected, tex), this);
			}
		}
		if (ImGui::CollapsingHeader("Tags", ImGuiTreeNodeFlags_DefaultOpen))
		{
			static std::string newTag;
			ImGui::SetNextItemWidth(100);
			ImGui::InputText("Add Tag", &newTag);
			ImGui::SameLine();
			if (ImGui::Button("Add"))
			{
				tagList[newTag].push_back(util::iso_8859_1_to_utf8(path));
				tagListReverse[path].push_back(newTag);
				saveTagList();
			}
			ImGui::Separator();
			ImGui::Text("Current tags on this texture");
			for (auto tag : tagListReverse[path])
			{
				ImGui::BulletText(tag.c_str());
				ImGui::SameLine();
				if (ImGui::Button(("Remove##" + tag).c_str()))
				{
					tagList[tag].erase(std::remove_if(tagList[tag].begin(), tagList[tag].end(), [&](const std::string& m) { return m == util::iso_8859_1_to_utf8(path); }), tagList[tag].end());
					tagListReverse[path].erase(std::remove_if(tagListReverse[path].begin(), tagListReverse[path].end(), [&](const std::string& t) { return t == tag; }), tagListReverse[path].end());
					saveTagList();
				}
			}
		}
	};

	auto isImageFile = [](const std::string& file) -> bool
	{
		return file.find(".bmp") != std::string::npos ||
			file.find(".tga") != std::string::npos ||
			file.find(".png") != std::string::npos ||
			file.find(".gif") != std::string::npos;
	};

	int displayedCount = 0;

	if (ImGui::BeginChild("right pane", ImVec2(ImGui::GetContentRegionAvail().x, bodyHeight), true))
	{
		static std::string currentFilterText = "";
		static std::vector<std::string> filteredFiles;

		const std::vector<std::string>* activeFiles = nullptr;
		std::vector<std::string> folderFiles;
		bool useFullPath = false;

		if (windowData.textureManageWindowSelectedTreeNode != nullptr && tagFilter == "")
		{
			for (auto file : windowData.textureManageWindowSelectedTreeNode->files)
			{
				if (isImageFile(file))
					folderFiles.push_back(file);
			}
			activeFiles = &folderFiles;
			useFullPath = false;
		}
		else if (tagFilter != "")
		{
			std::string cacheKey = tagFilter + (util::useCp949Encoding ? "|cp949" : "|utf8");
			if (currentFilterText != cacheKey)
			{
				currentFilterText = cacheKey;
				std::string filterEncoded = util::tolower(util::utf8_to_iso_8859_1(tagFilter));
				std::vector<std::string> filterTags = util::split(filterEncoded, " ");
				filteredFiles.clear();

				for (auto t : tagListReverse)
				{
					std::string lowerKey = util::tolower(t.first);
					bool match = true;
					for (auto tag : filterTags)
					{
						if (tag.empty())
							continue;
						bool tagOk = false;
						if (lowerKey.find(tag) != std::string::npos)
							tagOk = true;
						if (!tagOk)
						{
							for (auto fileTag : t.second)
								if (util::tolower(fileTag).find(tag) != std::string::npos)
								{
									tagOk = true;
									break;
								}
						}
						if (!tagOk)
						{
							match = false;
							break;
						}
					}
					if (match && isImageFile(t.first))
						filteredFiles.push_back(util::iso_8859_1_to_utf8(t.first));
				}
			}
			activeFiles = &filteredFiles;
			useFullPath = true;
		}

		if (activeFiles && !activeFiles->empty())
		{
			displayedCount = (int)activeFiles->size();
			ImGuiStyle& style = ImGui::GetStyle();

			if (isListView)
			{
				const float rowH = 24.0f;
				ImGuiListClipper clipper;
				clipper.Begin(displayedCount, rowH + style.ItemSpacing.y);
				while (clipper.Step())
				{
					for (int idx = clipper.DisplayStart; idx < clipper.DisplayEnd; idx++)
					{
						const std::string& file = (*activeFiles)[idx];
						std::string path = resolvePath(file, useFullPath);
						ImTextureID texture = getTexture(path);

						ImGui::PushID(idx);
						ImVec2 pos = ImGui::GetCursorScreenPos();
						float fullW = ImGui::GetContentRegionAvail().x;
						bool clicked = ImGui::Selectable("##row", false, ImGuiSelectableFlags_None, ImVec2(fullW, rowH));
						if (clicked)
							addOrSelectTexture(path);

						if (ImGui::BeginPopupContextItem("Texture Tags"))
						{
							drawContextMenu(path);
							ImGui::EndPopup();
						}
						else if (ImGui::IsItemHovered() && !tagListReverse[path].empty())
							ImGui::SetTooltip("%s", util::combine(tagListReverse[path], "\n").c_str());

						ImDrawList* dl = ImGui::GetWindowDrawList();
						const float iconSize = rowH - 4.0f;
						ImVec2 iconMin(pos.x + 2.0f, pos.y + 2.0f);
						ImVec2 iconMax(iconMin.x + iconSize, iconMin.y + iconSize);
						if (texture)
							dl->AddImage(texture, iconMin, iconMax);
						else
							dl->AddRectFilled(iconMin, iconMax, ImGui::GetColorU32(ImGuiCol_FrameBg));

						float textY = pos.y + (rowH - ImGui::GetTextLineHeight()) * 0.5f;
						dl->AddText(ImVec2(iconMax.x + 8.0f, textY), ImGui::GetColorU32(ImGuiCol_Text), file.c_str());
						ImGui::PopID();
					}
				}
			}
			else
			{
				const float spacing = style.ItemSpacing.x;
				const float pad = 4.0f;
				const float cardWidth = tileSize + pad * 2.0f;
				const float cardHeight = tileSize + ImGui::GetTextLineHeight() + pad * 3.0f;
				const float availWidth = ImGui::GetContentRegionAvail().x;
				const int columns = std::max(1, (int)((availWidth + spacing) / (cardWidth + spacing)));
				const int rows = (displayedCount + columns - 1) / columns;

				ImGuiListClipper clipper;
				clipper.Begin(rows, cardHeight + style.ItemSpacing.y);
				while (clipper.Step())
				{
					for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; row++)
					{
						for (int col = 0; col < columns; col++)
						{
							const int idx = row * columns + col;
							if (idx >= displayedCount)
								break;
							if (col > 0)
								ImGui::SameLine();

							const std::string& file = (*activeFiles)[idx];
							std::string path = resolvePath(file, useFullPath);
							ImTextureID texture = getTexture(path);

							ImGui::PushID(idx);
							ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(pad, pad));
							if (ImGui::BeginChild("##tile", ImVec2(cardWidth, cardHeight), true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
							{
								if (ImGui::ImageButtonEx(ImGui::GetID(path.c_str()), texture, ImVec2(tileSize, tileSize), ImVec2(0, 0), ImVec2(1, 1), ImVec2(0, 0), ImVec4(0, 0, 0, 0), ImVec4(1, 1, 1, 1)))
									addOrSelectTexture(path);

								if (ImGui::BeginPopupContextWindow("Texture Tags"))
								{
									drawContextMenu(path);
									ImGui::EndPopup();
								}
								else if (ImGui::IsItemHovered())
								{
									std::string tip = file;
									if (!tagListReverse[path].empty())
										tip += "\n" + util::combine(tagListReverse[path], "\n");
									ImGui::SetTooltip("%s", tip.c_str());
								}

								ImGui::TextUnformatted(file.c_str());
							}
							ImGui::EndChild();
							ImGui::PopStyleVar();
							ImGui::PopID();
						}
					}
				}
			}
		}
		else if (windowData.textureManageWindowSelectedTreeNode == nullptr && tagFilter == "")
		{
			UnityUI::emptyState("Select a folder to browse textures");
		}
		else
		{
			UnityUI::emptyState("No textures found");
		}
	}
	ImGui::EndChild();

	// Unity-style Project footer bar with item count and slim List/Tile size slider
	ImGui::Separator();
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(ImGui::GetStyle().FramePadding.x, 0.0f));
	ImGui::TextDisabled("%d item%s", displayedCount, displayedCount == 1 ? "" : "s");

	const float sliderWidth = 140.0f;
	const char* viewLabel = isListView ? "List" : "Tiles";
	const float labelWidth = ImGui::CalcTextSize("Tiles").x;
	const float rightStart = ImGui::GetContentRegionMax().x - sliderWidth - labelWidth - 18.0f;
	if (rightStart > 120.0f)
		ImGui::SameLine(rightStart);
	else
		ImGui::SameLine();

	ImGui::TextDisabled("%s", viewLabel);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(sliderWidth);
	float newSize = config.thumbnailSize.x;
	if (ImGui::SliderFloat("##TexTileSize", &newSize, 32.0f, 256.0f, ""))
	{
		config.thumbnailSize = ImVec2(newSize, newSize);
	}
	if (ImGui::IsItemDeactivatedAfterEdit())
		config.save();
	if (ImGui::IsItemHovered())
		ImGui::SetTooltip(isListView ? "List view (slide right for tiles)" : "Tile size: %.0f px (slide left for list view)", config.thumbnailSize.x);
	ImGui::PopStyleVar();

	ImGui::End();
}