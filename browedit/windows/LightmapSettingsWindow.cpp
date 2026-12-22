#include <browedit/BrowEdit.h>
#include <browedit/Lightmapper.h>
#include <browedit/Map.h>
#include <browedit/Node.h>
#include <browedit/components/Gnd.h>
#include <browedit/components/Rsw.h>
#include <glm/gtc/type_ptr.hpp>

void BrowEdit::showLightmapSettingsWindow()
{
	if (windowData.openLightmapSettings)
	{
		ImGui::OpenPopup("Lightmap Settings");
		windowData.openLightmapSettings = false;
	}

	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(460, 0), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSizeConstraints(ImVec2(380, 340), ImVec2(760, 760));
	if (ImGui::BeginPopupModal("Lightmap Settings"))
	{
		auto gnd = lightmapper->map->rootNode->getComponent<Gnd>();
		auto rsw = lightmapper->map->rootNode->getComponent<Rsw>();
		auto& settings = rsw->lightmapSettings;
		if (UnityUI::sectionHeader("Quality & Options", true))
		{
			ImGui::DragInt("Quality", &settings.quality, 1, 1, 10);
			ImGui::Checkbox("Shadows", &settings.shadows);
			ImGui::Checkbox("Height Edit Selection Only", &settings.heightSelectionOnly);
			ImGui::Checkbox("Old Shadow Formula (v3.561 and below)", &config.additiveShadow);
			ImGui::Checkbox("Run on GPU", &config.runOnGpu);
			ImGui::Checkbox("Add Wall Occlusion", &settings.addWallOcclusion);
			ImGui::Checkbox("Skip back.bmp / backside.bmp", &config.ignoreBacksideTexture);
			ImGui::Spacing();
		}
		if (UnityUI::sectionHeader("Range & Performance", true))
		{
			ImGui::DragInt2("Generate Range X", glm::value_ptr(settings.rangeX), 1, 0, gnd->width);
			ImGui::DragInt2("Generate Range Y", glm::value_ptr(settings.rangeY), 1, 0, gnd->height);
			ImGui::DragInt("Thread Count", &config.lightmapperThreadCount, 1, 1, 32);
			ImGui::DragInt("Update Interval (s)", &config.lightmapperRefreshTimer, 1, 1, 600);
			ImGui::Spacing();
		}

		ImGui::Separator();
		ImGui::Spacing();
		if (ImGui::Button("Generate", ImVec2(96, 0)))
		{
			settings.additiveShadow = config.additiveShadow;
			settings.ignoreBacksideTexture = config.ignoreBacksideTexture;
			settings.runOnGpu = config.runOnGpu;
			config.save();
			lightmapper->begin();
			ImGui::CloseCurrentPopup();
		}
		ImGui::SameLine();
		if (ImGui::Button("Cancel", ImVec2(80, 0)))
		{
			delete lightmapper;
			lightmapper = nullptr;
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
}
