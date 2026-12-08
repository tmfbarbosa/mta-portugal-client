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

A tentativa de invocar MSBuild falhou porque `msbuild` não está disponível. Também não foram encontrados `cl` nem uma instalação Visual Studio nos locais habituais. **Não foi compilado nem executado um cliente MTA com estas alterações.** A geração da solução e a revisão de APIs não provam que o código compila ou que a UI renderiza corretamente.

Não foram executados testes no servidor real. Faltam o endpoint confirmado, a verificação de compatibilidade cliente 1.7 DEV/servidor e todos os testes de aceitação listados em `MTP-CLIENT.md`.

## Publicação

O fork `tmfbarbosa/mta-portugal-client` foi criado através da sessão GitHub do navegador. A API ligada permite ler o repositório, mas a criação da branch devolveu HTTP 403 (`Resource not accessible by integration`). O ensaio de push via Git local falhou por falta de autenticação. Os commits locais e os patches exportados preservam o trabalho até a ligação GitHub receber acesso de escrita. Não considerar um PR publicado sem confirmar a respetiva URL.
