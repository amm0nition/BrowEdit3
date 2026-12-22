#include <browedit/BrowEdit.h>
#include <browedit/Node.h>
#include <browedit/Map.h>
#include <browedit/actions/SelectAction.h>
#include <browedit/components/Rsw.h>
#include <browedit/components/Gnd.h>
#include <browedit/HotkeyRegistry.h>


void BrowEdit::showObjectTree()
{
	ImGui::SetNextWindowSizeConstraints(ImVec2(180, 160), ImVec2(FLT_MAX, FLT_MAX));
	ImGui::Begin("Objects");
	if (maps.empty())
	{
		UnityUI::emptyState("No map loaded");
		ImGui::End();
		return;
	}
	if (font) ImGui::PushFont(font);
	for (auto m : maps)
	{
		buildObjectTree(m->rootNode, m);
	}
	if (font) ImGui::PopFont();

	ImGui::End();
}


void BrowEdit::buildObjectTree(Node* node, Map* map)
{
	if (node->children.size() > 0)
	{
		int flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnDoubleClick | ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
		if (std::find(map->selectedNodes.begin(), map->selectedNodes.end(), node) != map->selectedNodes.end())
			flags |= ImGuiTreeNodeFlags_Selected;
		bool opened = ImGui::TreeNodeEx(node->name.c_str(), flags);
		if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
		{
			map->doAction(new SelectAction(map, node, false, false), this);
		}
		if (opened)
		{
			for (auto n : node->children)
				buildObjectTree(n, map);
			ImGui::TreePop();
		}
	}
	else
	{
		int flags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanAvailWidth;
		if (std::find(map->selectedNodes.begin(), map->selectedNodes.end(), node) != map->selectedNodes.end())
			flags |= ImGuiTreeNodeFlags_Selected;

		// Soft, readable Unity-friendly type tints
		ImVec4 textColor = ImGui::GetStyleColorVec4(ImGuiCol_Text);
		if (node->getComponent<RswModel>())       textColor = ImVec4(0.88f, 0.88f, 0.88f, 1.0f);
		else if (node->getComponent<RswEffect>()) textColor = ImVec4(0.56f, 0.82f, 0.65f, 1.0f);
		else if (node->getComponent<RswSound>())  textColor = ImVec4(0.55f, 0.78f, 0.94f, 1.0f);
		else if (node->getComponent<RswLight>())  textColor = ImVec4(0.95f, 0.82f, 0.50f, 1.0f);

		ImGui::PushStyleColor(ImGuiCol_Text, textColor);
		ImGui::TreeNodeEx(node->name.c_str(), flags);
		ImGui::PopStyleColor();

		if (ImGui::IsItemClicked() && ImGui::IsMouseDoubleClicked(0))
		{
			HotkeyRegistry::runAction(HotkeyAction::ObjectEdit_FocusOnSelection);
		}
		if (ImGui::IsItemClicked())
		{
			bool ctrl = ImGui::GetIO().KeyCtrl;
			bool selected = std::find(map->selectedNodes.begin(), map->selectedNodes.end(), node) != map->selectedNodes.end();
			map->doAction(new SelectAction(map, node, ctrl, ctrl && selected), this);
		}
	}
}



