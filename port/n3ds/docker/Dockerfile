# The Halo3DS build's toolchain in one image: devkitPro's devkitARM, libctru,
# citro3d, picasso and 3dsxtool, with Debian's Clang for the engine's units
# (port/n3ds/build.py). Build: docker build -t halo3ds-build port/n3ds/docker
FROM devkitpro/devkitarm:latest
RUN apt-get update && apt-get install -y --no-install-recommends clang lld && rm -rf /var/lib/apt/lists/*
# makerom (Project_CTR, built from its tagged source), for the installable
# build: port/n3ds/build.py packs Halo3DS.cia when it finds it
RUN apt-get update && apt-get install -y --no-install-recommends build-essential git ca-certificates && rm -rf /var/lib/apt/lists/* \
    && git clone --depth 1 -b makerom-v0.19.0 https://github.com/3DSGuy/Project_CTR /tmp/ctr \
    && make -C /tmp/ctr/makerom deps && make -C /tmp/ctr/makerom -j4 \
    && cp "$(find /tmp/ctr/makerom -type f -name makerom -perm -u+x | head -1)" /usr/local/bin/makerom \
    && rm -rf /tmp/ctr
