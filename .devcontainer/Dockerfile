FROM fedora:45

# Install C++ toolchain, CMake, Ninja, debugging tools, and git
RUN dnf -y update && dnf -y install \
    gcc \
    gcc-c++ \
    gdb \
    cmake \
    ninja-build \
    git \
    gtest-devel \
    gmock-devel \
    && dnf clean all

# Add any project-specific -devel packages here, e.g.:
# RUN dnf -y install boost-devel openssl-devel && dnf clean all

# Create a non-root user matching typical host UID/GID
ARG USERNAME=spencer
ARG USER_UID=1000
ARG USER_GID=$USER_UID
RUN groupadd --gid $USER_GID $USERNAME \
    && useradd --uid $USER_UID --gid $USER_GID -m $USERNAME \
    && echo "$USERNAME ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/$USERNAME

USER $USERNAME