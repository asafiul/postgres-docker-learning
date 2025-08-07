FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    pkg-config \  
    libpq-dev \
    libfmt-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/

RUN mkdir build && cd build && \
    cmake .. && \
    make

FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    libpq5 \
    libfmt8 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /app/build/app /usr/local/bin/app

RUN chmod +x /usr/local/bin/app

WORKDIR /app

CMD ["app"]