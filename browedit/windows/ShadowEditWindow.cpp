#include <browedit/BrowEdit.h>
#include <browedit/Icons.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <browedit/Node.h>
#include <browedit/components/Rsw.h>
#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

bool shadowDropperEnabled = false;
void BrowEdit::showShadowEditWindow()
{
	if (!activeMapView)
		return;
	ImGui::SetNextWindowSizeConstraints(ImVec2(220, 160), ImVec2(FLT_MAX, FLT_MAX));
	ImGui::Begin("Shadow Edit Window");

	if (UnityUI::sectionHeader("Brush Settings", true))
	{
		ImGui::SliderInt("Brush Alpha", &shadowEditBrushAlpha, 0, 255);

		if (ImGui::IsKeyPressed(GLFW_KEY_KP_ADD))
			shadowEditBrushSize++;
		if (ImGui::IsKeyPressed(GLFW_KEY_KP_SUBTRACT))
			shadowEditBrushSize = glm::max(shadowEditBrushSize - 1, 1);

		ImGui::InputInt("Brush Size", &shadowEditBrushSize);
		ImGui::Checkbox("Smooth shadow edges", &shadowSmoothEdges);

		if (toolBarButton("Color Picker", ICON_DROPPER, "Picks a color from the shadowmap", ImVec4(1, 1, 1, 1)))
		{
			shadowDropperEnabled = !shadowDropperEnabled;
			cursor = shadowDropperEnabled ? dropperCursor : nullptr;
		}
		ImGui::SameLine();
		ImGui::TextDisabled("Pick alpha from shadowmap");
		ImGui::Spacing();
	}

	ImGui::End();
}