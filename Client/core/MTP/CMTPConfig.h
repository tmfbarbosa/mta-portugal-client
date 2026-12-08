// MTA Portugal Client. See LICENSE in the repository root.
#pragma once

#include <string>

class CMTPConfig
{
public:
    CMTPConfig();
    bool               IsEndpointConfigured() const { return !m_host.empty() && m_port != 0; }
    bool               UseNativeMenu() const { return m_nativeMenu; }
    const std::string& GetHost() const { return m_host; }
    unsigned short     GetPort() const { return m_port; }

private:
    std::string    m_host;
    unsigned short m_port{};
    bool           m_nativeMenu{};
};
