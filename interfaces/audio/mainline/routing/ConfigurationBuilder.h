/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <memory>

#include <core-impl/Module.h>

#include "Properties.h"
#include "routing/DeviceInventory.h"

namespace aidl::android::hardware::audio::core::mainline::routing {

// Names of the mix ports created by the builder.
inline constexpr const char* kPrimaryOutputMixPort = "primary output";
inline constexpr const char* kHiresOutputMixPort = "hra output";
inline constexpr const char* kMultichannelOutputMixPort = "multichannel output";
inline constexpr const char* kHdmiPcmMixPort = "hdmi direct pcm";
inline constexpr const char* kPassthroughOutputMixPort = "hdmi passthrough";
inline constexpr const char* kPrimaryInputMixPort = "primary input";
inline constexpr const char* kUsbOutputMixPort = "usb output";
inline constexpr const char* kUsbInputMixPort = "usb input";

inline constexpr uint32_t kHraOutputCutoff = 88200;

// Builds the Module::Configuration (device ports, mix ports, routes and
// initial port configs) from the discovered endpoints and assigns the device
// port ids back into the inventory.
//
// Layout:
//   * one device port per endpoint;
//   * four USB device port templates (device / headset, in / out) served
//     through connectExternalDevice();
//   * "primary output" (PRIMARY flag, plus FAST when the fast_latency_ms
//     property asks for it and it gets the framework a FastMixer) routed to
//     every output device port, restricted to 8 / 16-bit formats below
//     kHraOutputCutoff;
//   * "multichannel output" (DIRECT flag) routed to the outputs that accept
//     six or more channels, only when such outputs exist;
//   * "hdmi direct pcm" (DIRECT | DIRECT_PCM) with PCM capabilities probed
//     when the HDMI sink connects, not when the HAL starts;
//   * "hra output" (DIRECT | DIRECT_PCM flags, stereo, 24 / 32-bit / float at
//     kHraOutputCutoff and above) routed to the outputs that support high
//     resolution audio, only when such outputs exist;
//   * "hdmi passthrough" (DIRECT flag) routed to the HDMI template, only with
//     the hdmi.passthrough property. Its profiles start out empty (dynamic)
//     and are filled by ModuleMainline while an HDMI sink is connected;
//   * "primary input" routed from every input device port;
//   * "usb output" / "usb input" with dynamic profiles, routed to the USB
//     templates only.
std::unique_ptr<Module::Configuration> BuildConfiguration(DeviceInventory& inventory,
                                                          const Properties& properties);

}  // namespace aidl::android::hardware::audio::core::mainline::routing
