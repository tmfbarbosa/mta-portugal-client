// MTA Portugal Client. See LICENSE in the repository root.
#include "StdInc.h"
#include "CMTPConfig.h"

CMTPConfig::CMTPConfig()
{
    // Keep deployment details out of the UI and never guess a production endpoint.
    const SString path = CalcMTASAPath("mta/mtp-client.ini");
    char          host[256]{};
    char          port[16]{};
    const DWORD   hostLength = GetPrivateProfileStringA("server", "host", "", host, sizeof(host), path.c_str());
    const DWORD   portLength = GetPrivateProfileStringA("server", "port", "22003", port, sizeof(port), path.c_str());
    // A truncated hostname could point at a different server; fail closed instead.
    if (hostLength < sizeof(host) - 1)
        m_host = host;
    // Parse only decimal digits: strtoul accepts signs and can wrap a negative value
    // into a valid port on Windows. Reject truncated input before interpreting it.
    unsigned int value = 0;
    bool         validPort = portLength > 0 && portLength < sizeof(port) - 1;
    for (DWORD i = 0; validPort && i < portLength; ++i)
    {
        if (port[i] < '0' || port[i] > '9')
            validPort = false;
        else
        {
            value = value * 10 + (port[i] - '0');
            validPort = value <= 65535;
        }
    }
    if (validPort && value > 0)
        m_port = static_cast<unsigned short>(value);

    // A restart-only escape hatch keeps upstream tools available to developers.
    char nativeMenu[2]{};
    m_nativeMenu = GetEnvironmentVariableA("MTP_NATIVE_MENU", nativeMenu, sizeof(nativeMenu)) == 1 && nativeMenu[0] == '1';
}
