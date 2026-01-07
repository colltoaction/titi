FROM alpine:3.22 AS builder

RUN apk add --no-cache build-base flex bison

COPY . /usr/src/titi
WORKDIR /usr/src/titi

# Fix rsync/build artifacts if present (though .dockerignore helps)
RUN rm -f boot_extract

# Remove -lfl dependency if present
RUN sed -i 's/-lfl//g' mk/rules.mk

# Build static binary
RUN sed -i 's/CFLAGS =/CFLAGS = -static /' mk/config.mk && \
    mkdir -p bin && \
    make TITI=bin/titi bin/titi && \
    strip bin/titi

FROM scratch
COPY --from=builder /usr/src/titi/bin/titi /bin/titi
ENTRYPOINT ["/bin/titi"]
