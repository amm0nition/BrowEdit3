#include "BrowEdit.h"
#include <imgui.h>
#include <GLFW/glfw3.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_opengl3.h>
#include <backends/imgui_impl_glfw.h>
#include <browedit/gl/Texture.h>
#include <filesystem>

namespace UnityUI
{
    void applyTheme()
    {
        ImGuiStyle& style = ImGui::GetStyle();
        ImVec4* colors = style.Colors;

        // Unity Editor Dark Theme geometry
        style.Alpha = 1.0f;
        style.WindowPadding = ImVec2(8.0f, 8.0f);
        style.FramePadding = ImVec2(6.0f, 4.0f);
        style.CellPadding = ImVec2(6.0f, 4.0f);
        style.ItemSpacing = ImVec2(6.0f, 4.0f);
        style.ItemInnerSpacing = ImVec2(5.0f, 4.0f);
        style.IndentSpacing = 14.0f;
        style.ScrollbarSize = 12.0f;
        style.GrabMinSize = 10.0f;

        style.WindowBorderSize = 1.0f;
        style.ChildBorderSize = 1.0f;
        style.PopupBorderSize = 1.0f;
        style.FrameBorderSize = 1.0f;
        style.TabBorderSize = 0.0f;

        style.WindowRounding = 0.0f;
        style.ChildRounding = 2.0f;
        style.FrameRounding = 3.0f;
        style.PopupRounding = 3.0f;
        style.ScrollbarRounding = 6.0f;
        style.GrabRounding = 2.0f;
        style.TabRounding = 2.0f;

        style.WindowTitleAlign = ImVec2(0.0f, 0.5f);
        style.WindowMenuButtonPosition = ImGuiDir_None;
        style.ColorButtonPosition = ImGuiDir_Right;
        style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
        style.SelectableTextAlign = ImVec2(0.0f, 0.5f);
        style.DisplaySafeAreaPadding = ImVec2(3.0f, 3.0f);

        // Unity Editor Dark Theme palette (inspired by Unity 2021 - Unity 6)
        const ImVec4 bgPanel       = ImVec4(0.220f, 0.220f, 0.220f, 1.00f); // #383838
        const ImVec4 bgDark        = ImVec4(0.157f, 0.157f, 0.157f, 1.00f); // #282828
        const ImVec4 bgWell        = ImVec4(0.165f, 0.165f, 0.165f, 1.00f); // #2A2A2A
        const ImVec4 bgPopup       = ImVec4(0.192f, 0.192f, 0.192f, 0.98f); // #313131
        const ImVec4 borderDark    = ImVec4(0.125f, 0.125f, 0.125f, 1.00f); // #202020
        const ImVec4 headerBase    = ImVec4(0.243f, 0.243f, 0.243f, 1.00f); // #3E3E3E
        const ImVec4 headerHover   = ImVec4(0.282f, 0.282f, 0.282f, 1.00f); // #484848
        const ImVec4 btnBase       = ImVec4(0.345f, 0.345f, 0.345f, 1.00f); // #585858
        const ImVec4 btnHover      = ImVec4(0.404f, 0.404f, 0.404f, 1.00f); // #676767
        const ImVec4 btnActive     = ImVec4(0.275f, 0.376f, 0.486f, 1.00f); // #46607C
        const ImVec4 accentBlue    = ImVec4(0.173f, 0.365f, 0.529f, 1.00f); // #2C5D87
        const ImVec4 accentBright  = ImVec4(0.227f, 0.475f, 0.733f, 1.00f); // #3A79BB
        const ImVec4 textPrimary   = ImVec4(0.878f, 0.878f, 0.878f, 1.00f); // #E0E0E0
        const ImVec4 textDisabled  = ImVec4(0.502f, 0.502f, 0.502f, 1.00f); // #808080

        colors[ImGuiCol_Text]                  = textPrimary;
        colors[ImGuiCol_TextDisabled]          = textDisabled;
        colors[ImGuiCol_WindowBg]              = bgPanel;
        colors[ImGuiCol_ChildBg]               = bgWell;
        colors[ImGuiCol_PopupBg]               = bgPopup;
        colors[ImGuiCol_Border]                = borderDark;
        colors[ImGuiCol_BorderShadow]          = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);

        colors[ImGuiCol_FrameBg]               = bgWell;
        colors[ImGuiCol_FrameBgHovered]        = ImVec4(0.200f, 0.200f, 0.200f, 1.00f);
        colors[ImGuiCol_FrameBgActive]         = ImVec4(0.141f, 0.141f, 0.141f, 1.00f);

        colors[ImGuiCol_TitleBg]               = bgDark;
        colors[ImGuiCol_TitleBgActive]         = bgDark;
        colors[ImGuiCol_TitleBgCollapsed]      = bgDark;
        colors[ImGuiCol_MenuBarBg]             = ImVec4(0.149f, 0.149f, 0.149f, 1.00f);

        colors[ImGuiCol_ScrollbarBg]           = ImVec4(0.169f, 0.169f, 0.169f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]         = ImVec4(0.361f, 0.361f, 0.361f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered]  = ImVec4(0.439f, 0.439f, 0.439f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabActive]   = ImVec4(0.522f, 0.522f, 0.522f, 1.00f);

        colors[ImGuiCol_CheckMark]             = ImVec4(0.820f, 0.820f, 0.820f, 1.00f);
        colors[ImGuiCol_SliderGrab]            = ImVec4(0.480f, 0.480f, 0.480f, 1.00f);
        colors[ImGuiCol_SliderGrabActive]      = accentBright;

        colors[ImGuiCol_Button]                = btnBase;
        colors[ImGuiCol_ButtonHovered]         = btnHover;
        colors[ImGuiCol_ButtonActive]          = btnActive;

        colors[ImGuiCol_Header]                = headerBase;
        colors[ImGuiCol_HeaderHovered]         = headerHover;
        colors[ImGuiCol_HeaderActive]          = accentBlue;

        colors[ImGuiCol_Separator]             = borderDark;
        colors[ImGuiCol_SeparatorHovered]      = accentBright;
        colors[ImGuiCol_SeparatorActive]       = accentBright;

        colors[ImGuiCol_ResizeGrip]            = ImVec4(0.35f, 0.35f, 0.35f, 0.30f);
        colors[ImGuiCol_ResizeGripHovered]     = ImVec4(0.50f, 0.50f, 0.50f, 0.65f);
        colors[ImGuiCol_ResizeGripActive]      = accentBright;

        colors[ImGuiCol_Tab]                   = bgDark;
        colors[ImGuiCol_TabHovered]            = ImVec4(0.290f, 0.290f, 0.290f, 1.00f);
        colors[ImGuiCol_TabActive]             = bgPanel;
        colors[ImGuiCol_TabUnfocused]          = bgDark;
        colors[ImGuiCol_TabUnfocusedActive]    = ImVec4(0.212f, 0.212f, 0.212f, 1.00f);

        colors[ImGuiCol_DockingPreview]        = ImVec4(0.227f, 0.475f, 0.733f, 0.55f);
        colors[ImGuiCol_DockingEmptyBg]        = bgDark;

        colors[ImGuiCol_PlotLines]             = ImVec4(0.65f, 0.65f, 0.65f, 1.00f);
        colors[ImGuiCol_PlotLinesHovered]      = accentBright;
        colors[ImGuiCol_PlotHistogram]         = accentBright;
        colors[ImGuiCol_PlotHistogramHovered]  = ImVec4(0.32f, 0.58f, 0.85f, 1.00f);

        colors[ImGuiCol_TableHeaderBg]         = ImVec4(0.184f, 0.184f, 0.184f, 1.00f);
        colors[ImGuiCol_TableBorderStrong]     = borderDark;
        colors[ImGuiCol_TableBorderLight]      = ImVec4(0.180f, 0.180f, 0.180f, 1.00f);
        colors[ImGuiCol_TableRowBg]            = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
        colors[ImGuiCol_TableRowBgAlt]         = ImVec4(1.00f, 1.00f, 1.00f, 0.03f);

        colors[ImGuiCol_TextSelectedBg]        = ImVec4(0.227f, 0.475f, 0.733f, 0.45f);
        colors[ImGuiCol_DragDropTarget]        = accentBright;
        colors[ImGuiCol_NavHighlight]          = accentBright;
        colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
        colors[ImGuiCol_NavWindowingDimBg]     = ImVec4(0.00f, 0.00f, 0.00f, 0.35f);
        colors[ImGuiCol_ModalWindowDimBg]      = ImVec4(0.00f, 0.00f, 0.00f, 0.50f);

        // Ensure opaque window background for multi-viewports
        if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
        {
            style.WindowRounding = 0.0f;
            colors[ImGuiCol_WindowBg].w = 1.0f;
        }
    }

    bool sectionHeader(const char* label, bool defaultOpen)
    {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_FramePadding;
        if (defaultOpen)
            flags |= ImGuiTreeNodeFlags_DefaultOpen;

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.0f, 4.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);
        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.243f, 0.243f, 0.243f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.282f, 0.282f, 0.282f, 1.00f));
        ImGui::PushStyleColor(ImGuiCol_HeaderActive, ImVec4(0.173f, 0.365f, 0.529f, 1.00f));
        bool open = ImGui::CollapsingHeader(label, flags);
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar(2);
        return open;
    }

    void emptyState(const char* message)
    {
        ImGui::Spacing();
        ImGui::Spacing();
        ImVec2 avail = ImGui::GetContentRegionAvail();
        ImVec2 textSize = ImGui::CalcTextSize(message);
        if (avail.x > textSize.x)
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail.x - textSize.x) * 0.5f);
        ImGui::TextDisabled("%s", message);
        ImGui::Spacing();
    }

    void statusDivider()
    {
        ImVec2 p = ImGui::GetCursorScreenPos();
        float h = ImGui::GetTextLineHeight();
        ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x, p.y + 1), ImVec2(p.x, p.y + h - 1), ImGui::GetColorU32(ImVec4(0.40f, 0.40f, 0.40f, 0.65f)), 1.0f);
        ImGui::Dummy(ImVec2(1.0f, h));
    }

    bool isWindowDocked(const char* name)
    {
        ImGuiWindow* w = ImGui::FindWindowByName(name);
        return w != nullptr && w->DockNode != nullptr;
    }
}

bool BrowEdit::imguiBegin()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;       // Enable Keyboard Controls
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;           // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;         // Enable Multi-Viewport / Platform Windows
    io.ConfigFlags |= ImGuiConfigFlags_DpiEnableScaleFonts;
    io.ConfigFlags |= ImGuiConfigFlags_DpiEnableScaleViewports;

    //io.ConfigViewportsNoAutoMerge = true;
    //io.ConfigViewportsNoTaskBarIcon = true;

    // Apply unified Unity Editor dark style
    UnityUI::applyTheme();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Load Fonts (Segoe UI for UI chrome + Malgun Gothic merged for Korean Hangul glyphs)
    if (std::filesystem::exists("data/segoeui.ttf"))
        font = io.Fonts->AddFontFromFileTTF("data/segoeui.ttf", 17.0f);
    else
        font = io.Fonts->AddFontDefault();

    ImFontConfig koreanConfig;
    koreanConfig.MergeMode = true;
    koreanConfig.PixelSnapH = true;
    if (std::filesystem::exists("C:/Windows/Fonts/malgun.ttf"))
        io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/malgun.ttf", 17.0f, &koreanConfig, io.Fonts->GetGlyphRangesKorean());
    else if (std::filesystem::exists("data/BATANG.ttf"))
        io.Fonts->AddFontFromFileTTF("data/BATANG.ttf", 17.0f, &koreanConfig, io.Fonts->GetGlyphRangesKorean());

    io.Fonts->Build();


    ImGui::GetCurrentContext()->PlatformLocaleDecimalPoint = *localeconv()->decimal_point;
    return true;
}

void BrowEdit::imguiEnd()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}


void BrowEdit::imguiLoopBegin()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    auto viewport = ImGui::GetMainViewport();
    statusBarHeight = ImGui::GetTextLineHeight() + 10.0f;
    ImVec2 dockSize(viewport->WorkSize.x, viewport->WorkSize.y - config.toolbarHeight() - statusBarHeight);
    ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y + config.toolbarHeight()));
    ImGui::SetNextWindowSize(dockSize);
    ImGui::SetNextWindowViewport(viewport->ID);
    ImGuiWindowFlags host_window_flags = 0;
    host_window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDocking;
    host_window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    host_window_flags |= ImGuiWindowFlags_NoScrollbar;
    host_window_flags |= ImGuiWindowFlags_NoBackground;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("BrowEditDock", NULL, host_window_flags);
    ImGui::PopStyleVar(3);
    dockspaceId = ImGui::GetID("DockSpace");
    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode | ImGuiDockNodeFlags_NoCloseButton);
    ImGui::End();
}


void BrowEdit::imguiLoopEnd()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Update and Render additional Platform Windows
    // (Platform functions may change the current OpenGL context, so we save/restore it to make it easier to paste this code elsewhere.
    //  For this specific demo app we could also call glfwMakeContextCurrent(window) directly)
    //if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}