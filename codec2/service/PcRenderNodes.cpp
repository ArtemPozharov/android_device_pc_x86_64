/*
 * Copyright (C) 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "PcRenderNodes.h"

#include <limits.h>
#include <unistd.h>

namespace android::pc {

namespace {

constexpr int kFirstRenderMinor = 128;
constexpr int kLastRenderMinor = 135;

}  // namespace

std::optional<PcRenderNode> findRenderNode(const PcNodeProbe &probe) {
    for (int minor = kFirstRenderMinor; minor <= kLastRenderMinor; minor++) {
        const std::string node = "/dev/dri/renderD" + std::to_string(minor);
        std::optional<PcNodeCaps> caps = probe(node.c_str());
        if (caps) return PcRenderNode{node, *caps};
    }
    return std::nullopt;
}

std::string readDriverName(const std::string &node) {
    const std::string link = "/sys/class/drm/" + node.substr(node.rfind('/') + 1) + "/device/driver";
    char target[PATH_MAX];
    const ssize_t size = readlink(link.c_str(), target, sizeof(target));
    if (size <= 0) return {};
    const std::string path(target, static_cast<size_t>(size));
    return path.substr(path.rfind('/') + 1);
}

}  // namespace android::pc
