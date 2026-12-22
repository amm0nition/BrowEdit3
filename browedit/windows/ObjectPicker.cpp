#include "ObjectPicker.h"
#include "browedit/BrowEdit.h"
#include "browedit/Node.h"

#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>
#include <algorithm>

ObjectPicker::ObjectPicker(BrowEdit* browEdit) {
	this->browEdit = browEdit;
	this->windowData = &browEdit->windowData;
}

float ObjectPicker::getTileSize() const {
	return std::clamp(browEdit->config.thumbnailSize.x, 32.0f, 256.0f);
}

bool ObjectPicker::isListView() const {
	return getTileSize() <= 48.0f;
}

float ObjectPicker::getFooterHeight() const {
	return ImGui::GetTextLineHeight() + 8.0f;
}

void ObjectPicker::drawViewFooter() {
	ImGui::Separator();
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(ImGui::GetStyle().FramePadding.x, 0.0f));
	ImGui::TextDisabled("%d item%s", lastItemCount, lastItemCount == 1 ? "" : "s");

	const float sliderWidth = 140.0f;
	const bool listMode = isListView();
	const char* viewLabel = listMode ? "List" : "Tiles";
	const float labelWidth = ImGui::CalcTextSize("Tiles").x;
	const float rightStart = ImGui::GetContentRegionMax().x - sliderWidth - labelWidth - 18.0f;
	if (rightStart > 120.0f)
		ImGui::SameLine(rightStart);
	else
		ImGui::SameLine();

	ImGui::TextDisabled("%s", viewLabel);
	ImGui::SameLine();
	ImGui::SetNextItemWidth(sliderWidth);
	float newSize = browEdit->config.thumbnailSize.x;
	if (ImGui::SliderFloat("##PickerTileSize", &newSize, 32.0f, 256.0f, ""))
	{
		browEdit->config.thumbnailSize = ImVec2(newSize, newSize);
	}
	if (ImGui::IsItemDeactivatedAfterEdit())
		browEdit->config.save();
	if (ImGui::IsItemHovered())
		ImGui::SetTooltip(listMode ? "List view (slide right for tiles)" : "Tile size: %.0f px (slide left for list view)", browEdit->config.thumbnailSize.x);
	ImGui::PopStyleVar();
}

void ObjectPicker::showWindow() {
	if (!beginShowWindow())
		return;

	if (!verticalLayoutSet) {
		verticalLayout = canVerticalLayout && ImGui::GetContentRegionAvail().x < 300;
		verticalLayoutSet = true;
	}

	lastItemCount = 0;
	showSearchOptions();
	showTreePanel();
	showContentPanel();
	drawViewFooter();
	endShowWindow();
}

bool ObjectPicker::beginShowWindow() {
	ImGui::SetNextWindowSizeConstraints(ImVec2(360, 200), ImVec2(FLT_MAX, FLT_MAX));
	bool* pOpen = UnityUI::isWindowDocked(windowTitle.c_str()) ? nullptr : &windowData->objectWindowVisible;
	if (!ImGui::Begin(windowTitle.c_str(), pOpen))
	{
		ImGui::End();
		return false;
	}

	return true;
}

void ObjectPicker::endShowWindow() {
	ImGui::End();
}

void ObjectPicker::showSearchOptions() {
	const float toggleW = canVerticalLayout ? (ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.x) : 0.0f;
	const float clearW = (canFilter && !filter.empty()) ? (ImGui::GetFrameHeight() + ImGui::GetStyle().ItemSpacing.x) : 0.0f;

	if (canFilter) {
		const float searchW = std::max(80.0f, ImGui::GetContentRegionAvail().x - toggleW - clearW);
		ImGui::SetNextItemWidth(searchW);
		ImGui::InputTextWithHint("##Filter", "Search...", &filter);
		if (!filter.empty()) {
			ImGui::SameLine();
			if (ImGui::Button("X##ClearFilter", ImVec2(ImGui::GetFrameHeight(), 0)))
				filter.clear();
		}
		if (canVerticalLayout)
			ImGui::SameLine();
	}

	if (canVerticalLayout) {
		ImGui::Checkbox("##vertical", &verticalLayout);
		if (ImGui::IsItemHovered())
			ImGui::SetTooltip("Toggle vertical / horizontal split");
	}
}

void ObjectPicker::showTreePanel() {
	if (!canTreeExplore)
		return;

	const float availH = std::max(60.0f, ImGui::GetContentRegionAvail().y - getFooterHeight() - 4.0f);
	ImGui::BeginChild("left pane", ImVec2(verticalLayout ? 0.0f : 220.0f, verticalLayout ? std::min(180.0f, availH * 0.4f) : availH), true);

	onShowTreePanel();

	ImGui::EndChild();

	if (!verticalLayout)
		ImGui::SameLine();
}

void ObjectPicker::showContentPanel() {
	const float contentH = std::max(60.0f, ImGui::GetContentRegionAvail().y - getFooterHeight() - 4.0f);
	ImGui::BeginChild("right pane", ImVec2(verticalLayout ? 0 : ImGui::GetContentRegionAvail().x, contentH), true);
	style = &ImGui::GetStyle();
	window_visible_x2 = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;

	if (canTreeExplore) {
		if (windowData->objectWindowSelectedTreeNode != nullptr && filter == "") {
			onShowContentPanel();
		}
		else if (filter != "") {
			std::string filter8859 = util::utf8_to_iso_8859_1(filter);
			util::tolowerInPlace(filter8859);
			if (currentFilterText != filter8859)
			{
				onDoSearch();
			}
			processClippedContent((int)filteredFiles.size(), [&](int idx) {
				buildBox(filteredFiles[idx], true);
			});
		}
		else {
			UnityUI::emptyState("Select a folder to browse items");
		}
	}
	else {
		onShowContentPanel();
	}

	ImGui::EndChild();
}

void ObjectPicker::postBuildBox() {
	if (isListView())
		return;
	const float cardW = getTileSize() + 8.0f;
	float last_button_x2 = ImGui::GetItemRectMax().x;
	float next_button_x2 = last_button_x2 + style->ItemSpacing.x + cardW;
	if (next_button_x2 < window_visible_x2)
		ImGui::SameLine();
}

void ObjectPicker::clearClipboard() {
	for (auto n : browEdit->newNodes)
		delete n.first;
	browEdit->newNodes.clear();
}

void ObjectPicker::buildTreeNodes(util::FileIO::Node* node, std::string parent) {
	for (auto f : node->directories)
	{
		int flags = ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth;
		if (f.second->directories.size() == 0)
			flags |= ImGuiTreeNodeFlags_Bullet;
		if (f.second == windowData->objectWindowSelectedTreeNode)
			flags |= ImGuiTreeNodeFlags_Selected;

		bool open = ImGui::TreeNodeEx((f.second->name + "##" + parent + f.second->name).c_str(), flags);

		if (ImGui::IsItemClicked())
			windowData->objectWindowSelectedTreeNode = f.second;

		if (open) {
			buildTreeNodes(f.second, parent + f.second->name + "\\");
			ImGui::TreePop();
		}
	}
}

void ObjectPicker::startTreeNode(const char* nodeName, const std::string& path) {
	auto root = util::FileIO::directoryNode(path);
	if (!root)
		return;
	if (ImGui::TreeNodeEx(nodeName, ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_SpanAvailWidth))
	{
		if (ImGui::IsItemClicked())
			windowData->objectWindowSelectedTreeNode = root;
		buildTreeNodes(root, std::string(nodeName));
		ImGui::TreePop();
	}
	else if (ImGui::IsItemClicked())
		windowData->objectWindowSelectedTreeNode = root;
}

void ObjectPicker::processClippedContent(int itemsSize, const std::function<void(int)>& action) {
	lastItemCount = itemsSize;
	if (itemsSize <= 0)
	{
		UnityUI::emptyState("No items found");
		return;
	}

	if (isListView())
	{
		const float rowHeight = 24.0f + ImGui::GetStyle().ItemSpacing.y;
		ImGuiListClipper clipper;
		clipper.Begin(itemsSize, rowHeight);
		while (clipper.Step())
		{
			for (int idx = clipper.DisplayStart; idx < clipper.DisplayEnd; idx++)
				action(idx);
		}
		return;
	}

	const float sz = getTileSize();
	const float pad = 4.0f;
	float thumbnailWidth = sz + pad * 2.0f;
	float thumbnailHeight = sz + ImGui::GetTextLineHeight() + pad * 3.0f;
	float spacing = ImGui::GetStyle().ItemSpacing.x;

	float availableWidth = ImGui::GetContentRegionAvail().x;
	int columns = std::max(1, (int)((availableWidth + spacing) / (thumbnailWidth + spacing)));

	int rows = (int)((itemsSize + columns - 1) / columns);

	float rowHeight = thumbnailHeight + ImGui::GetStyle().ItemSpacing.y;

	ImGuiListClipper clipper;
	clipper.Begin(rows, rowHeight);

	while (clipper.Step()) {
		for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; row++)
		{
			for (int col = 0; col < columns; col++)
			{
				const int idx = row * columns + col;
				if (idx >= itemsSize)
					break;

				action(idx);
			}
		}
	}
}