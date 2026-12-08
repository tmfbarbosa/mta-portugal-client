# MTA Portugal Client — Fase 1 / 0.1.0 DEV

Fork controlado de [multitheftauto/mtasa-blue](https://github.com/multitheftauto/mtasa-blue), baseado no commit `20738cd809610388d2a08e199e783fbae75ea933` (1.7 em desenvolvimento). A compatibilidade com o servidor MTA Portugal ainda precisa de ser verificada. O histórico e a licença GPL do projeto original são preservados.

## Implementação

- `Client/core/MTP/CMTPConfig`: lê o destino em `mta/mtp-client.ini`, dentro da instalação do cliente. Um host vazio ou uma porta inválida desativa a entrada. A configuração é lida no arranque.
- `CMTPBranding`: nome MTA Portugal, versão própria `0.1.0 DEV` e atribuição ao Multi Theft Auto.
- `CMTPMainMenu`: UI CEGUI nativa com ENTRAR NA CIDADE, DEFINIÇÕES e SAIR. A entrada usa o nickname guardado pelo MTA e chama diretamente `CConnectManager::Connect`. Os erros, progresso, cancelamento e validações pertencem ao fluxo nativo.
- `CMainMenu`: encaminha apenas o conteúdo offline para a UI MTP, preservando o ciclo nativo de fade/cursor e o menu durante uma sessão. A UI MTP fica oculta enquanto as definições nativas estão abertas e é destruída antes dos restantes elementos do menu.
- O glob `**.cpp`/`**.h` do projeto Client Core inclui os novos ficheiros na geração da solução.

Não há alterações ao servidor, resources Lua, motor Lua, networking, anti-cheat, hooks essenciais ou crash handling. Nesta fase o branding é textual no menu: os ícones, splash, instalador e updater continuam como trabalho posterior.

## Configuração do destino

1. Copiar `Client/core/MTP/mtp-client.ini.example` para `<instalação do cliente>\mta\mtp-client.ini`.
2. Na secção `[server]`, preencher `host` com o endereço confirmado do servidor, sem prefixo `mtasa://`, porta ou caminho.
3. Ajustar `port` para a porta de jogo confirmada. `22003` é apenas o valor predefinido do MTA, não uma confirmação da porta do MTA Portugal.
4. Reiniciar o cliente. Sem host configurado, o menu indica o ficheiro a preencher e mantém ENTRAR NA CIDADE desativado.
5. Configurar o nickname nas definições nativas. Um nickname inválido é tratado pelo MTA ao tentar ligar.

O endereço de produção não foi fornecido nesta tarefa e não foi inventado. Não guardar passwords ou outros segredos neste ficheiro nem no Git.

## Fallback de desenvolvimento

Numa janela PowerShell, antes de iniciar a cópia DEV:

```powershell
$env:MTP_NATIVE_MENU = '1'
& 'C:\caminho\para\cliente-dev\Multi Theft Auto.exe'
```

Substituir o caminho pelo executável real. Para voltar ao menu MTP, fechar o cliente, executar `Remove-Item Env:MTP_NATIVE_MENU` nessa janela e voltar a abrir. Esta variável só é lida no arranque e não é um controlo de acesso ao servidor.

## Compilação e regras do fork

Seguir os pré-requisitos e passos Windows no [README oficial](README.md): Visual Studio 2026, Desktop development with C++, MFC v145 e DirectX SDK. Gerar com `win-create-projects.bat`, compilar **Client Core / x86**, e instalar os dados com `win-install-data.bat` numa cópia DEV separada.

O cliente upstream desta base é 1.7 DEV. Não assumir compatibilidade com um servidor 1.6 sem teste real.

As regras de versão e bibliotecas continuam em `Shared/sdk/version.h`. Não distribuir publicamente uma build `VERSION_TYPE_CUSTOM`. Para desenvolvimento com anti-cheat ativo, preparar a versão `VERSION_TYPE_UNSTABLE` conforme as instruções oficiais e usar a biblioteca de desenvolvimento indicada pelo MTA. Uma distribuição pública exige a configuração Nightly e a `netc.dll` de fork support indicada nesse ficheiro. O rótulo visual DEV não altera o tipo de build nem garante suporte anti-cheat. Esta fase não altera versões de protocolo ou bibliotecas de rede e não produz uma release pública.

## Aceitação no cliente real (pendente)

1. Arrancar offline sem configuração: ver o nome, versão DEV e entrada desativada.
2. Configurar um servidor de teste autorizado e nickname válido: ENTRAR NA CIDADE abre o progresso de ligação nativo; testar cancelamento, timeout e erro de versão.
3. Testar nickname inválido e porta inválida/fora de 1–65535.
4. Abrir/fechar DEFINIÇÕES repetidamente, incluindo mudanças de resolução e proporção; verificar foco, cursor, ausência de sobreposição e regresso ao menu.
5. Ligar, abrir o menu em jogo, desligar e regressar ao menu MTP; a sessão não deve ser interrompida pelo menu personalizado.
6. Testar `MTP_NATIVE_MENU=1` e confirmar que o menu original está disponível.
7. Testar 800×600, 1280×720, 1920×1080 e ultrawide, bem como mensagens de erro, perguntas iniciais e encerramento.

Consultar `MTP-VALIDATION.md` para a evidência local desta implementação. A lista acima não representa testes já executados.
