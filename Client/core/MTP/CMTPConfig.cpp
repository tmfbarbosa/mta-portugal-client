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
    GetPrivateProfileStringA("server", "port", "22003", port, sizeof(port), path.c_str());
    // A truncated hostname could point at a different server; fail closed instead.
    if (hostLength < sizeof(host) - 1)
        m_host = host;
    char*               end = nullptr;
    const unsigned long value = strtoul(port, &end, 10);
    if (end != port && *end == '\0' && value > 0 && value <= 65535)
        m_port = static_cast<unsigned short>(value);

    // A restart-only escape hatch keeps upstream tools available to developers.
    char nativeMenu[2]{};
    m_nativeMenu = GetEnvironmentVariableA("MTP_NATIVE_MENU", nativeMenu, sizeof(nativeMenu)) == 1 && nativeMenu[0] == '1';
}
