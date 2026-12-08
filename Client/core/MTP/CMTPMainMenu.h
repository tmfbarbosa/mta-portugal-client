// MTA Portugal Client. See LICENSE in the repository root.
#pragma once

#include "CMTPConfig.h"
#include <gui/CGUI.h>

class CMainMenu;

class CMTPMainMenu
{
public:
    CMTPMainMenu(CGUI* gui, CMainMenu& owner);
    ~CMTPMainMenu();
    bool IsEnabled() const { return !m_config.UseNativeMenu(); }
    void SetVisible(bool visible, bool interactive);

private:
    bool            OnEnter(CGUIElement* element);
    bool            OnSettings(CGUIElement* element);
    bool            OnQuit(CGUIElement* element);
    CGUI*           m_gui;
    CMainMenu&      m_owner;
    CMTPConfig      m_config;
    CGUIScrollPane* m_root;
    CGUIButton*     m_enter;
    bool            m_visible{};
    bool            m_interactive{};
};
