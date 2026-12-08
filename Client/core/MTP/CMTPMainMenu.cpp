// MTA Portugal Client. See LICENSE in the repository root.
#include "StdInc.h"
#include "CMTPMainMenu.h"
#include "CMTPBranding.h"

CMTPMainMenu::CMTPMainMenu(CGUI* gui, CMainMenu& owner) : m_gui(gui), m_owner(owner)
{
    // A separate root lets the upstream menu remain intact as a development fallback.
    m_root = gui->CreateScrollPane();
    m_root->SetProperty("ContentPaneAutoSized", "False");
    m_root->SetPosition(CVector2D(0.10f, 0.15f), true);
    m_root->SetSize(CVector2D(0.80f, 0.70f), true);
    m_root->SetAlwaysOnTop(true);
    m_root->SetVisible(false);

    auto label = [this](const char* text, float y, float height)
    {
        auto* item = m_gui->CreateLabel(m_root, text);
        item->SetPosition(CVector2D(0.05f, y), true);
        item->SetSize(CVector2D(0.90f, height), true);
        item->SetHorizontalAlign(CGUI_ALIGN_HORIZONTALCENTER);
        item->SetTextColor(255, 255, 255);
        return item;
    };
    label(CMTPBranding::GetTitle(), 0.04f, 0.12f)->SetFont("default-bold-small");
    label(CMTPBranding::GetVersion(), 0.18f, 0.10f);
    label(m_config.IsEndpointConfigured() ? "Bem-vindo ao MTA Portugal." : "Servidor por configurar em mta/mtp-client.ini.", 0.30f, 0.12f);

    auto button = [this](const char* text, float y)
    {
        auto* item = m_gui->CreateButton(m_root, text);
        item->SetPosition(CVector2D(0.20f, y), true);
        item->SetSize(CVector2D(0.60f, 0.11f), true);
        return item;
    };
    m_enter = button("ENTRAR NA CIDADE", 0.46f);
    m_enter->SetClickHandler(GUI_CALLBACK(&CMTPMainMenu::OnEnter, this));
    button(
        "DEFINI\xC3\x87\xC3\x95"
        "ES",
        0.61f)
        ->SetClickHandler(GUI_CALLBACK(&CMTPMainMenu::OnSettings, this));
    button("SAIR", 0.76f)->SetClickHandler(GUI_CALLBACK(&CMTPMainMenu::OnQuit, this));
}

CMTPMainMenu::~CMTPMainMenu()
{
    // Recursive destruction also removes callbacks before the owner is torn down.
    m_gui->DestroyElementRecursive(m_root);
}

void CMTPMainMenu::SetVisible(bool visible, bool interactive)
{
    m_interactive = visible && interactive;
    m_root->SetEnabled(m_interactive);
    m_enter->SetEnabled(m_interactive && m_config.IsEndpointConfigured());
    if (visible != m_visible)
    {
        m_visible = visible;
        m_root->SetVisible(visible);
        if (visible)
            m_root->BringToFront();
    }
}

bool CMTPMainMenu::OnEnter(CGUIElement*)
{
    if (!m_interactive || m_owner.GetIsIngame() || !m_config.IsEndpointConfigured())
        return false;
    std::string nick;
    CVARS_GET("nick", nick);
    // Delegate validation, version detection, errors and connection progress to MTA.
    return CCore::GetSingleton().GetConnectManager()->Connect(m_config.GetHost().c_str(), m_config.GetPort(), nick.c_str(), "");
}

bool CMTPMainMenu::OnSettings(CGUIElement*)
{
    if (!m_interactive || m_owner.GetIsIngame())
        return false;
    m_owner.GetSettingsWindow()->SetVisible(true);
    SetVisible(false, false);
    return true;
}

bool CMTPMainMenu::OnQuit(CGUIElement*)
{
    if (!m_interactive || m_owner.GetIsIngame())
        return false;
    CCommands::GetSingleton().Execute("exit", "");
    return true;
}
