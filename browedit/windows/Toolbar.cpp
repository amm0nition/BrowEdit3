#include <Windows.h>
#include <glad/gl.h>
#include <browedit/Icons.h>
#include <browedit/BrowEdit.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <browedit/components/Gnd.h>
#include <browedit/components/Rsw.h>
#include <browedit/util/ResourceManager.h>
#include <browedit/gl/Texture.h>
#include <browedit/Node.h>
#include <browedit/HotkeyRegistry.h>

#define IMGUI_DEFINE_MATH_OPERATORS
#include <imgui.h>
#include <imgui_internal.h>

class Image;

void BrowEdit::toolbar()
{
	auto viewport = ImGui::GetMainViewport();
	statusBarHeight = ImGui::GetTextLineHeight() + 10.0f;

	auto drawToolbarDivider = [&](float height)
	{
		ImVec2 p = ImGui::GetCursorScreenPos();
		float pad = 6.0f;
		ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x + 4.0f, p.y + pad), ImVec2(p.x + 4.0f, p.y + height - pad), ImGui::GetColorU32(ImVec4(0.35f, 0.35f, 0.35f, 0.7f)), 1.0f);
		ImGui::Dummy(ImVec2(9.0f, height));
	};

	const ImGuiWindowFlags chromeFlags = 0
		| ImGuiWindowFlags_NoDocking
		| ImGuiWindowFlags_NoTitleBar
		| ImGuiWindowFlags_NoResize
		| ImGuiWindowFlags_NoScrollbar
		| ImGuiWindowFlags_NoMove
		| ImGuiWindowFlags_NoSavedSettings
		| ImGuiWindowFlags_NoBringToFrontOnFocus
		| ImGuiWindowFlags_NoFocusOnAppearing
		| ImGuiWindowFlags_NoNavFocus;

	ImGui::SetNextWindowViewport(viewport->ID);
	ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y));
	ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, config.toolbarHeight()));

	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.145f, 0.145f, 0.145f, 1.00f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(10.0f, 10.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 5.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(4.0f, 4.0f));
	ImGui::Begin("Toolbar", 0, chromeFlags);

	// Bottom hairline border (Unity toolbar style)
	{
		ImVec2 wp = ImGui::GetWindowPos();
		ImVec2 ws = ImGui::GetWindowSize();
		ImGui::GetWindowDrawList()->AddLine(ImVec2(wp.x, wp.y + ws.y - 1.0f), ImVec2(wp.x + ws.x, wp.y + ws.y - 1.0f), ImGui::GetColorU32(ImVec4(0.10f, 0.10f, 0.10f, 1.0f)), 1.0f);
	}

	const char* modeLabel = "???";
	if (editMode == EditMode::Texture)        modeLabel = "Texture";
	else if (editMode == EditMode::Height)    modeLabel = "Height";
	else if (editMode == EditMode::Object)    modeLabel = "Object";
	else if (editMode == EditMode::Gat)       modeLabel = "GAT";
	else if (editMode == EditMode::Wall)      modeLabel = "Wall";
	else if (editMode == EditMode::Color)     modeLabel = "Color";
	else if (editMode == EditMode::Shadow)    modeLabel = "Shadow";
	else if (editMode == EditMode::Sprite)    modeLabel = "Sprite";
	else if (editMode == EditMode::Cinematic) modeLabel = "Cinematic";
	else if (editMode == EditMode::Water)     modeLabel = "Water";
	else if (editMode == EditMode::SkyMap)    modeLabel = "SkyMap";

	// Vertically centered active mode badge
	ImVec2 badgeStart = ImGui::GetCursorScreenPos();
	float btnH = config.toolbarButtonSize;
	ImVec2 labelSz = ImGui::CalcTextSize(modeLabel);
	float badgeW = 92.0f;
	ImGui::GetWindowDrawList()->AddRectFilled(badgeStart, ImVec2(badgeStart.x + badgeW, badgeStart.y + btnH), ImGui::GetColorU32(ImVec4(0.19f, 0.19f, 0.19f, 1.0f)), 3.0f);
	ImGui::GetWindowDrawList()->AddRect(badgeStart, ImVec2(badgeStart.x + badgeW, badgeStart.y + btnH), ImGui::GetColorU32(ImVec4(0.11f, 0.11f, 0.11f, 1.0f)), 3.0f);
	ImGui::GetWindowDrawList()->AddText(ImVec2(badgeStart.x + (badgeW - labelSz.x) * 0.5f, badgeStart.y + (btnH - labelSz.y) * 0.5f), ImGui::GetColorU32(ImGuiCol_Text), modeLabel);
	ImGui::Dummy(ImVec2(badgeW, btnH));
	ImGui::SameLine();
	drawToolbarDivider(btnH);
	ImGui::SameLine();

	toolBarToggleButton("heightmode", ICON_EDIT_HEIGHT, editMode == EditMode::Height, "Height edit mode", HotkeyAction::EditMode_Height, config.toolbarButtonsHeightEdit);
	ImGui::SameLine();
	toolBarToggleButton("texturemode", ICON_EDIT_TEXTURE, editMode == EditMode::Texture, "Texture edit mode", HotkeyAction::EditMode_Texture, config.toolbarButtonsTextureEdit);
	ImGui::SameLine();
	toolBarToggleButton("objectmode", ICON_EDIT_OBJECT, editMode == EditMode::Object, "Object edit mode", HotkeyAction::EditMode_Object, config.toolbarButtonsObjectEdit);
	ImGui::SameLine();
	toolBarToggleButton("gatmode", ICON_EDIT_GAT, editMode == EditMode::Gat, "Gat edit mode", HotkeyAction::EditMode_Gat, config.toolbarButtonsGatEdit);
	ImGui::SameLine();
	toolBarToggleButton("wallmode", ICON_EDIT_WALL, editMode == EditMode::Wall, "Wall edit mode", HotkeyAction::EditMode_Wall, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("color", ICON_EDIT_COLOR, editMode == EditMode::Color, "Color edit mode", HotkeyAction::EditMode_Color, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("shadow", ICON_EDIT_SHADOW, editMode == EditMode::Shadow, "Shadow edit mode", HotkeyAction::EditMode_Shadow, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("sprite", ICON_EDIT_SPRITE, editMode == EditMode::Sprite, "Sprite edit mode", HotkeyAction::EditMode_Sprite, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("cinematic", ICON_EDIT_CINEMATIC, editMode == EditMode::Cinematic, "Cinematic Mode", HotkeyAction::EditMode_Cinematic, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("watermode", ICON_VIEW_WATER_ON, editMode == EditMode::Water, "Water edit mode", HotkeyAction::EditMode_Water, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	toolBarToggleButton("skymapmode", ICON_VIEW_FOG_ON, editMode == EditMode::SkyMap, "SkyMap edit mode", HotkeyAction::EditMode_SkyMap, config.toolbarButtonsWallEdit);
	ImGui::SameLine();
	drawToolbarDivider(btnH);
	ImGui::SameLine();

	if (editMode == EditMode::Object)
	{
		toolBarToggleButton("showObjectWindow", windowData.objectWindowVisible ? ICON_OBJECTPICKER_OPEN : ICON_OBJECTPICKER_CLOSE, windowData.objectWindowVisible, "Toggle object window", HotkeyAction::ObjectEdit_ToggleObjectWindow, config.toolbarButtonsObjectEdit);
		ImGui::SameLine();
	}
	if (editMode == EditMode::Texture)
	{
		toolBarToggleButton("showTextureWindow", windowData.textureManageWindowVisible ? ICON_TEXTUREPICKER_OPEN : ICON_TEXTUREPICKER_CLOSE, windowData.textureManageWindowVisible, "Toggle texture window", HotkeyAction::TextureEdit_ToggleTextureWindow, config.toolbarButtonsTextureEdit);
		ImGui::SameLine();
	}

	if (toolBarToggleButton("undo", ICON_UNDO, false, "Undo") && activeMapView)
		HotkeyRegistry::runAction(HotkeyAction::Global_Undo);
	ImGui::SameLine();
	if (toolBarToggleButton("redo", ICON_REDO, false, "Redo") && activeMapView)
		HotkeyRegistry::runAction(HotkeyAction::Global_Redo);
	ImGui::SameLine();
	if (toolBarToggleButton("copy", ICON_COPY, false, "Copy") && activeMapView)
		activeMapView->map->copySelection();
	ImGui::SameLine();
	if (toolBarToggleButton("paste", ICON_PASTE, false, "Paste") && activeMapView)
		activeMapView->map->pasteSelection(this);

	ImGui::End();
	ImGui::PopStyleVar(4);
	ImGui::PopStyleColor();

	ImGui::SetNextWindowViewport(viewport->ID);
	ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y + viewport->WorkSize.y - statusBarHeight));
	ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, statusBarHeight));

	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.140f, 0.140f, 0.140f, 1.00f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(10.0f, 10.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 4.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::Begin("Statusbar", 0, chromeFlags);

	// Top hairline border (Unity status bar style)
	{
		ImVec2 wp = ImGui::GetWindowPos();
		ImVec2 ws = ImGui::GetWindowSize();
		ImGui::GetWindowDrawList()->AddLine(ImVec2(wp.x, wp.y), ImVec2(wp.x + ws.x, wp.y), ImGui::GetColorU32(ImVec4(0.10f, 0.10f, 0.10f, 1.0f)), 1.0f);
	}

	ImGui::TextDisabled("BrowEdit3");

	static char images[100];
	if (util::ResourceManager<Image>::count() > 0)
		sprintf_s(images, 100, "Images: %zu  ", util::ResourceManager<Image>::count());
	else
		sprintf_s(images, 100, "");

	std::string stats = std::format("Tex: {}  Models: {}  {}RAM: {:.3g} {}/{:.3g} {}  GPU: {:.3g} {}/{:.3g} {}",
		util::ResourceManager<gl::Texture>::count(), util::ResourceManager<Rsm>::count(), images,
		util::toUnitSize(memoryLimits.systemUsed), util::toSizeUnit(memoryLimits.systemUsed), util::toUnitSize(memoryLimits.systemSize), util::toSizeUnit(memoryLimits.systemSize),
		util::toUnitSize(memoryLimits.gpuUsed), util::toSizeUnit(memoryLimits.gpuUsed), util::toUnitSize(memoryLimits.gpuSize), util::toSizeUnit(memoryLimits.gpuSize)
	);
	auto len = ImGui::CalcTextSize(stats.c_str());
	float rightX = ImGui::GetWindowWidth() - len.x - 12.0f;
	ImGui::SameLine(rightX);
	ImGui::TextDisabled("%s", stats.c_str());

	if (activeMapView)
	{
		if (!activeMapView->map->rootNode->getComponent<Gnd>()) {
			if (!activeMapView->map->mapHasNoGnd) {
				std::cerr << "Map has no gnd" << std::endl;
				activeMapView->map->mapHasNoGnd = true;
			}
		}
		else
		{
			int objectCount = 0;
			activeMapView->map->rootNode->traverse([&objectCount](Node* n) { if (n->getComponent<RswObject>()) objectCount++; });
			activeMapView->calculateFps();

			stats = std::format("{}  |  Tiles: {}  Lightmaps: {}  Objects: {}  FPS: {:.1f}", activeMapView->map->name.c_str(), activeMapView->map->rootNode->getComponent<Gnd>()->tiles.size(), activeMapView->map->rootNode->getComponent<Gnd>()->lightmaps.size(), objectCount, activeMapView->fps);
			auto len2 = ImGui::CalcTextSize(stats.c_str());

			ImGui::SameLine(rightX - len2.x - 20.0f);
			ImGui::Text("%s", stats.c_str());
			ImGui::SameLine(rightX - 10.0f);
			UnityUI::statusDivider();
		}
	}
	ImGui::SameLine(100);
	ImGui::End();
	ImGui::PopStyleVar(3);
	ImGui::PopStyleColor();
}