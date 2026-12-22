#include <browedit/BrowEdit.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <browedit/Node.h>
#include <browedit/util/Util.h>
#include <browedit/components/ImguiProps.h>
#include <browedit/components/Rsw.h>

void BrowEdit::showObjectProperties()
{
	ImGui::SetNextWindowSizeConstraints(ImVec2(240, 200), ImVec2(FLT_MAX, FLT_MAX));
	ImGui::Begin("Properties");

	if (!activeMapView || activeMapView->map->selectedNodes.empty())
	{
		UnityUI::emptyState(activeMapView ? "No object selected" : "No map loaded");
		ImGui::End();
		return;
	}

	if (activeMapView->map->selectedNodes.size() == 1)
	{
		ImGui::TextDisabled("Name");
		ImGui::SameLine();
		ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
		if (util::InputText(this, activeMapView->map, activeMapView->map->selectedNodes[0], "##Name", &activeMapView->map->selectedNodes[0]->name, 0, "Renaming"))
		{
			if (util::utf8_to_iso_8859_1(activeMapView->map->selectedNodes[0]->name).size() > 40)
				activeMapView->map->selectedNodes[0]->name = util::iso_8859_1_to_utf8(util::utf8_to_iso_8859_1(activeMapView->map->selectedNodes[0]->name).substr(0, 40));
			activeMapView->map->selectedNodes[0]->onRename(activeMapView->map);
		}
		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		if (activeMapView->map->selectedNodes.size() == 1)
			for (auto c : activeMapView->map->selectedNodes[0]->components)
			{
				auto props = dynamic_cast<ImguiProps*>(c);
				if (props)
					props->buildImGui(this);
			}
	}
	else
	{
		ImGui::TextDisabled("%zu objects selected", activeMapView->map->selectedNodes.size());
		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();
	}

	RswObject::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	RswLight::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	RswModel::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	RswEffect::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	LubEffect::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	LubWindEffect::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	EvilsPawEffect::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	StrEffect::buildImGuiMulti(this, activeMapView->map->selectedNodes);
	RswSound::buildImGuiMulti(this, activeMapView->map->selectedNodes);

	ImGui::End();
}
