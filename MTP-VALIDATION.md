# Validação local — 8 de dezembro de 2026

Base: `20738cd809610388d2a08e199e783fbae75ea933`, branch `feat/mtp-client-phase1`.

## Verificações executadas

- `utils/premake5.exe vs2026`: terminou com código 0; gerou `Build/MTASA.sln` e `Build/Client Core.vcxproj`.
- O projeto Client Core gerado contém `CMTPConfig.cpp`, `CMTPMainMenu.cpp` e os três headers MTP. Não foi necessário alterar o sistema de build.
- `utils/clang-format.ps1`: executado conforme `AGENTS.md` do upstream. As alterações mantiveram-se limitadas aos ficheiros da Fase 1.
- `Build/tmp/clang-format.exe --dry-run --Werror` sobre os sete ficheiros C++ novos/alterados: terminou sem erros de formatação.
- `git diff --check`: sem erros.
- Revisão dos contratos nos headers reais: assinaturas de `CGUI`, callbacks, `CSettings::IsVisible`, `CConnectManager::Connect`, leitura de nickname e destruição recursiva de elementos.
- Revisão de âmbito: alterações de implementação apenas em `Client/core/CMainMenu.cpp`, `CMainMenu.h` e `Client/core/MTP/`. Nenhuma alteração a servidor, scripts Lua, bibliotecas de rede, anti-cheat, hooks ou crash handlers.

## Limites desta validação

A tentativa de invocar MSBuild localmente falhou porque `msbuild` não está disponível. Também não foram encontrados `cl` nem uma instalação Visual Studio nos locais habituais. A compilação foi por isso transferida para GitHub Actions. **O cliente ainda não foi executado para testar a UI ou a ligação.**

Não foram executados testes no servidor real. Faltam o endpoint confirmado, a verificação de compatibilidade cliente 1.7 DEV/servidor e todos os testes de aceitação listados em `MTP-CLIENT.md`.

## Publicação

O acesso de escrita do conector foi concedido pelo utilizador e os commits foram publicados na branch `feat/mtp-client-phase1`. O [PR #1](https://github.com/tmfbarbosa/mta-portugal-client/pull/1) está aberto como rascunho. As árvores dos commits publicados foram comparadas com as árvores locais, com resultado idêntico.

## Compilação no GitHub Actions

A [primeira execução](https://github.com/tmfbarbosa/mta-portugal-client/actions/runs/48060857640) compilou com sucesso Windows x64/ARM64 e Linux x64/ARM64. Esses resultados não validam o Client Core, excluído das plataformas diferentes de x86. macOS foi cancelado.

Windows x86 encontrou um único erro de compilação no código MTP: `C2039`, por usar `MoveToFront` em vez de `CGUIElement::BringToFront`. A chamada foi corrigida no commit `8b4c0bf`, confirmada no SDK real e reformatada. A [compilação do PR](https://github.com/tmfbarbosa/mta-portugal-client/actions/runs/48078514452) foi iniciada para verificar a correção.

A [execução da branch corrigida](https://github.com/tmfbarbosa/mta-portugal-client/actions/runs/48078500439), no commit `8b4c0bfc405ae0cac9b4f22b5c113df9de896edc`, **passou em Windows x86, x64 e ARM64 e em Linux x64 e ARM64**. O job `windows-win32` terminou com sucesso e os logs registam:

- Compilação de `CMTPConfig.cpp` e `CMTPMainMenu.cpp`.
- Geração de `Bin/mta/core.dll` pelo projeto Client Core.
- `Build succeeded` e `0 Error(s)`.
- Criação do artefacto `InstallFiles-win32` (228 679 955 bytes), disponível nessa execução. SHA-256 do artefacto: `ff489b737fc742d3b07170b42ba36ca60e3fd7f263bc3232cbbed107d0fbf958`.

O [workflow Tests](https://github.com/tmfbarbosa/mta-portugal-client/actions/runs/48078514470) também passou: **313 testes de 73 suites**, em x86 Debug. São testes existentes do projeto; não incluem aceitação visual ou gameplay do menu MTP.

A execução duplicada associada ao evento do PR e os trabalhos macOS podem ter um estado independente; não são a evidência utilizada para a compilação x86 acima. Os testes dentro do jogo, cancelamento de ligação, resoluções, transições e compatibilidade com o servidor continuam pendentes. O artefacto é uma build DEV para teste numa instalação separada, não uma release pública.
