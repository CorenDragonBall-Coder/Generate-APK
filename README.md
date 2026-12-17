# Generate-APK

Prova de conceito, para fins educacionais, que gera APKs Android com GitHub Actions.

## Compilar outro repositório

1. Abra a aba **Actions** e escolha **Build APK from another repository**.
2. Clique em **Run workflow** e informe o repositório (`dono/nome` ou URL).
3. Ao terminar, baixe o APK na seção **Artifacts** da execução.

| Campo | Para que serve | Padrão |
|---|---|---|
| `repository` | Repositório público a compilar | obrigatório |
| `ref` | Branch, tag ou SHA | branch padrão |
| `directory` | Pasta que contém o `settings.gradle` | `.` |
| `variant` | `debug` ou `release` | `debug` |
| `java` | Versão do JDK (11, 17 ou 21) | `17` |
| `gradle` | Versão do Gradle, se o projeto não tiver wrapper | `9.6.0` |

### Limitações

- Funciona com projetos Android baseados em Gradle. Projetos Flutter, React Native e outros que exigem ferramentas extras não são preparados.
- Repositórios privados não são suportados.
- APKs `release` saem sem assinatura (a menos que o projeto configure a própria) e não podem ser instalados assim.
- Projetos antigos podem exigir outro JDK ou Gradle.

### Segurança

Compilar um projeto **executa o código dele**. O workflow não recebe segredos, tem permissão somente de leitura e não usa cache, mas isso não é um isolamento completo. Compile apenas repositórios em que você confia.

## App de exemplo

A pasta `app/` contém um app nativo mínimo em C++ (`NativeActivity`). Ele abre uma tela vazia e escreve uma mensagem no Logcat (tag `MeuAppCpp`). O workflow **Generate Android APK** o compila a cada push e pull request.

Para compilar localmente, use JDK 17, Gradle 9.6.0 e o Android SDK:

```sh
gradle assembleDebug
```

## Licença

[GPL-3.0](LICENSE)
