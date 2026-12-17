# Generate-APK

Prova de conceito, para fins educacionais, que gera APKs Android com GitHub Actions.

Este repositório oferece dois fluxos de compilação:

| Workflow | Quando executa | Resultado |
|---|---|---|
| **Generate Android APK** (`build-apk.yml`) | Push ou pull request nas branches `main`/`master`, além de execução manual | Compila o app de exemplo deste repositório |
| **Build APK from another repository** (`build-external.yml`) | Somente por execução manual | Compila um projeto Gradle Android público informado pelo usuário |

Os dois workflows usam Ubuntu, JDK configurável e Gradle, e disponibilizam os APKs gerados na seção **Artifacts** da execução.

## Compilar o app de exemplo

A pasta `app/` contém um app nativo mínimo em C++ (`NativeActivity`). Ele abre uma tela vazia e escreve no Logcat a mensagem `App C++ iniciado com sucesso no Android!`, na tag `MeuAppCpp`.

O workflow **Generate Android APK** está em `.github/workflows/build-apk.yml` e funciona assim:

- é iniciado por push ou pull request nas branches `main`/`master`;
- também pode ser iniciado manualmente em **Actions** > **Generate Android APK** > **Run workflow**;
- usa JDK 17 e Gradle 9.6.0;
- executa `gradle assembleDebug --stacktrace`;
- publica o APK como o artifact `app-debug-apk`.

No fim da execução, abra a página da execução em **Actions**, vá até **Artifacts** e baixe `app-debug-apk`.

Para compilar o app localmente, instale JDK 17, o Android SDK/NDK e Gradle 9.6.0. A configuração atual usa compile SDK 36 e NDK `28.2.13676358`:

```sh
gradle assembleDebug
```

O APK será gerado em `app/build/outputs/apk/debug/`. Para criar uma versão release sem publicar:

```sh
gradle assembleRelease
```

> Um APK `release` gerado por este workflow não possui a chave de assinatura do projeto. Ele também pode não ser instalável até ser firmado com uma chave adequada.

## Compilar outro repositório

1. Abra a aba **Actions** e escolha **Build APK from another repository**.
2. Clique em **Run workflow** e informe o repositório (`dono/nome` ou URL).
3. Ajuste opcionalmente o branch, a pasta, a variante, o JDK e o Gradle.
4. Ao terminar, baixe o APK na seção **Artifacts** da execução.

| Campo | Para que serve | Padrão |
|---|---|---|
| `repository` | Repositório público a compilar | obrigatório |
| `ref` | Branch, tag ou SHA | branch padrão |
| `directory` | Pasta do projeto que contém `settings.gradle`/`settings.gradle.kts` ou `build.gradle`/`build.gradle.kts` | `.` |
| `variant` | `debug` ou `release` | `debug` |
| `java` | Versão do JDK (11, 17 ou 21) | `17` |
| `gradle` | Versão do Gradle, se o projeto não tiver wrapper | `9.6.0` |

O workflow valida o nome do repositório, baixa submódulos recursivamente e remove `local.properties` antes da compilação. Se a pasta tiver `gradlew` com o wrapper Gradle, o wrapper é usado; caso contrário, será usada a versão informada no campo `gradle`.

O nome do artifact segue o formato `apk-dono-nome-debug` ou `apk-dono-nome-release`, conforme a variante escolhida.

### Limitações

- Funciona com projetos Android baseados em Gradle. Projetos Flutter, React Native e outros que exigem ferramentas extras não são preparados.
- Repositórios privados não são suportados.
- APKs `release` saem sem assinatura (a menos que o projeto configure a própria) e não podem ser instalados assim.
- Projetos antigos podem exigir outro JDK ou Gradle.
- O projeto precisa estar disponível no repositório público sem downloads ou credenciais adicionais.

### Segurança

Compilar um projeto **executa o código dele**. O workflow não recebe segredos, tem permissão somente de leitura e não usa cache, mas isso não é um isolamento completo. Compile apenas repositórios em que você confia.

## Licença

[GPL-3.0](LICENSE)
