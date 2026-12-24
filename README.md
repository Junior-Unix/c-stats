# c-stats

Estatísticas geradas por um programa em C e servidas via Apache, tudo em Docker.

## Arquitetura

- **Apache (`apache/`)** — entrada pública: container `httpd:2.4-alpine` publicando `8080:80` e servindo os arquivos gerados a partir do volume compartilhado (`/var/www/html/stats`).
- **Stats em C (`stats.c`)** — serviço interno: build próprio, roda só na rede `backend` (sem portas publicadas) e escreve os dados em `/app/data`.
- **Volume persistente `stats_data`** — compartilhado entre os dois serviços; mantém os dados entre reinícios dos containers.

## Como rodar

```bash
docker compose up -d --build
```

Depois acesse http://localhost:8080 . Para parar: `docker compose down` (os dados do volume são mantidos).
