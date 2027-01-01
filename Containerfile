FROM quay.io/fedora/fedora-minimal:45 AS bzfs
ENV BZFLAG_VERSION="2.4.32"
RUN dnf install --assumeyes --setopt=install_weak_deps=False \
    autoconf automake c-ares-devel findutils gcc-c++ gzip libcurl-devel libtool make tar zlib-devel \
  && dnf clean all
WORKDIR /build
RUN curl --fail --silent --show-error --location --output=/tmp/bzflag.tar.gz \
    "https://github.com/BZFlag-Dev/bzflag/archive/refs/tags/v${BZFLAG_VERSION}.tar.gz" \
  && tar --extract --gzip --strip-components=1 --file=/tmp/bzflag.tar.gz \
  && rm /tmp/bzflag.tar.gz
RUN ./autogen.sh \
  && ./configure --disable-bzadmin --disable-client \
  && make --jobs="$(nproc)" \
  && make install-strip

FROM quay.io/fedora/fedora-minimal:45
RUN dnf install --assumeyes --setopt=install_weak_deps=False \
    c-ares clang clang-tools-extra cmake compiler-rt gcc-c++ jq libcurl lld llvm ninja-build zlib \
  && dnf clean all
COPY --from=bzfs /build/include/bzfsAPI.h /usr/local/include/bzflag/bzfsAPI.h
COPY --from=bzfs /usr/local/bin/bzfs /usr/local/bin/bzfs
ARG HOST_UID=1000
RUN useradd --create-home --uid="${HOST_UID}" dev
USER dev
WORKDIR /work
