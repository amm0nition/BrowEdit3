#include <browedit/BrowEdit.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <browedit/actions/Action.h>

void BrowEdit::showUndoWindow()
{
	ImGui::SetNextWindowSizeConstraints(ImVec2(200, 140), ImVec2(FLT_MAX, FLT_MAX));
	bool* pOpen = UnityUI::isWindowDocked("Undo stack") ? nullptr : &windowData.undoVisible;
	ImGui::Begin("Undo stack", pOpen);
	if (!activeMapView)
	{
		UnityUI::emptyState("No map loaded");
		ImGui::End();
		return;
	}

	ImGui::TextDisabled("Undo: %zu  |  Redo: %zu", activeMapView->map->undoStack.size(), activeMapView->map->redoStack.size());
	ImGui::Separator();

	if (ImGui::BeginListBox("##stack", ImGui::GetContentRegionAvail()))
	{
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.72f, 0.90f, 0.90f));
		for (auto it = activeMapView->map->redoStack.rbegin(); it != activeMapView->map->redoStack.rend(); it++)
		{
			ImGui::Selectable(("[Redo] " + (*it)->time + "  " + (*it)->str()).c_str());
		}
		ImGui::PopStyleColor();

		int c = 0;
		for (auto it = activeMapView->map->undoStack.rbegin(); it != activeMapView->map->undoStack.rend(); it++)
		{
			ImGui::Selectable(((*it)->time + "  " + (*it)->str()).c_str());
			c++;
			if (c > 100)
			{
				ImGui::TextDisabled("...");
				break;
			}
		}
		ImGui::EndListBox();
	}
	ImGui::End();
}
