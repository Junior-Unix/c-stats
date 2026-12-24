FROM debian:bookworm-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY stats.c .
RUN gcc -O2 -Wall -Wextra -o stats stats.c
FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends curl ca-certificates && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY --from=build /src/stats ./stats
ENV PORT=8080
EXPOSE 8080
CMD ["sh", "-c", "mkdir -p /data; date -Is > /data/status.txt; echo stats:8080 >> /data/status.txt; exec ./stats"]
