# Ideias que eu tenho

## Spawn de processos

Tive uma ideia para spawn de processos:
    O kernel pode ter uma thread que cria processos em uma lista.


## VFS

Atualmente, meu VFS funciona atraves de namespaces, como "fd0:/" e etc.
Mas e se cada processo enxergasse sua propria lista?
digamos que cada usuário tem sua pasta home, seu ambiente de trabalho, equivalente a "/home/USER" no linux
isso seria representado por "user0:/"(exemplo), mas um processo pode enxergar só "user:/", um alias por usuário. Isso auxiliaria para sandboxing e em capacidades, claro, usários só apareceriam futuramente.
