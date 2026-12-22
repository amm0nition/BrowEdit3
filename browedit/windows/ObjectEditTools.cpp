#include <browedit/BrowEdit.h>
#include <browedit/HotkeyRegistry.h>
#include <imgui.h>
#include <browedit/Icons.h>

void BrowEdit::showObjectEditToolsWindow()
{
	ImGui::SetNextWindowSizeConstraints(ImVec2(220, 200), ImVec2(FLT_MAX, FLT_MAX));
	ImGui::Begin("Object Edit Tools");

	if (UnityUI::sectionHeader("Clipboard & Actions", true))
	{
		hotkeyButton("Copy", HotkeyAction::Global_Copy);
		ImGui::SameLine();
		hotkeyButton("Paste", HotkeyAction::Global_Paste);
		ImGui::SameLine();
		hotkeyButton("Delete", HotkeyAction::ObjectEdit_Delete);
		hotkeyButton("Create Prefab", HotkeyAction::ObjectEdit_CreatePrefab);
		ImGui::SameLine();
		hotkeyButton("Focus", HotkeyAction::ObjectEdit_FocusOnSelection);
		ImGui::Spacing();
	}

	if (UnityUI::sectionHeader("Flip & Scale", true))
	{
		hotkeyButton("Flip H", HotkeyAction::ObjectEdit_FlipHorizontal);
		ImGui::SameLine();
		hotkeyButton("Flip V", HotkeyAction::ObjectEdit_FlipVertical);

		hotkeyButton("Inv Scale X", HotkeyAction::ObjectEdit_InvertScaleX);
		ImGui::SameLine();
		hotkeyButton("Inv Scale Y", HotkeyAction::ObjectEdit_InvertScaleY);
		ImGui::SameLine();
		hotkeyButton("Inv Scale Z", HotkeyAction::ObjectEdit_InvertScaleZ);
		ImGui::Spacing();
	}

	if (UnityUI::sectionHeader("Nudge & Rotate", true))
	{
		if (activeMapView)
		{
			if (toolBarToggleButton("localglobal", activeMapView->pivotPoint == MapView::PivotPoint::Local ? ICON_PIVOT_ROT_LOCAL : ICON_PIVOT_ROT_GLOBAL, false, "Toggle pivot point (Local / Group Center)", config.toolbarButtonsObjectEdit))
			{
				if (activeMapView->pivotPoint == MapView::PivotPoint::Local)
					activeMapView->pivotPoint = MapView::PivotPoint::GroupCenter;
				else
					activeMapView->pivotPoint = MapView::PivotPoint::Local;
			}
			ImGui::SameLine();
			ImGui::TextDisabled(activeMapView->pivotPoint == MapView::PivotPoint::Local ? "Pivot: Local" : "Pivot: Group Center");
		}

		ImGui::Checkbox("Use Grid Size for Nudge / Rotate", &useGridForNudge);
		if (!useGridForNudge)
		{
			ImGui::InputFloat("Nudge Step", &nudgeDistance);
			ImGui::InputFloat("Rotate Step", &rotateDistance);
		}

		ImGui::TextDisabled("Nudge");
		hotkeyButton("X-##nudge", HotkeyAction::ObjectEdit_NudgeXNeg);
		ImGui::SameLine();
		hotkeyButton("X+##nudge", HotkeyAction::ObjectEdit_NudgeXPos);
		ImGui::SameLine();
		hotkeyButton("Y-##nudge", HotkeyAction::ObjectEdit_NudgeYNeg);
		ImGui::SameLine();
		hotkeyButton("Y+##nudge", HotkeyAction::ObjectEdit_NudgeYPos);
		ImGui::SameLine();
		hotkeyButton("Z-##nudge", HotkeyAction::ObjectEdit_NudgeZNeg);
		ImGui::SameLine();
		hotkeyButton("Z+##nudge", HotkeyAction::ObjectEdit_NudgeZPos);

		ImGui::TextDisabled("Rotate");
		hotkeyButton("X-##rot", HotkeyAction::ObjectEdit_RotXNeg);
		ImGui::SameLine();
		hotkeyButton("X+##rot", HotkeyAction::ObjectEdit_RotXPos);
		ImGui::SameLine();
		hotkeyButton("Y-##rot", HotkeyAction::ObjectEdit_RotYNeg);
		ImGui::SameLine();
		hotkeyButton("Y+##rot", HotkeyAction::ObjectEdit_RotYPos);
		ImGui::SameLine();
		hotkeyButton("Z-##rot", HotkeyAction::ObjectEdit_RotZNeg);
		ImGui::SameLine();
		hotkeyButton("Z+##rot", HotkeyAction::ObjectEdit_RotZPos);
		ImGui::Spacing();
	}

	if (UnityUI::sectionHeader("Randomize Rotation", false))
	{
		hotkeyButton("Randomize X", HotkeyAction::ObjectEdit_RandomXRotation);
		ImGui::SameLine();
		hotkeyButton("Randomize Y", HotkeyAction::ObjectEdit_RandomYRotation);
		ImGui::SameLine();
		hotkeyButton("Randomize Z", HotkeyAction::ObjectEdit_RandomZRotation);
		ImGui::Spacing();
	}

	ImGui::End();
}