/*
 * SPDX-FileCopyrightText: Copyright (c) 2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 * SPDX-License-Identifier: Apache-2.0
 */

#include <cucascade/memory/config.hpp>
#include <cucascade/memory/reservation_manager_configurator.hpp>
#include <cucascade/memory/topology_discovery.hpp>

#include <gtest/gtest.h>

#include <cstddef>
#include <variant>
#include <vector>

namespace cucascade {
namespace memory {

TEST(reservation_manager_configurator, zero_gpus_falls_back_to_all_topology_gpus)
{
  system_topology_info topology;
  topology.gpus = {{0, 0}, {1, 0}, {2, 1}};

  reservation_manager_configurator config;
  config.set_number_of_gpus(0);

  const auto configs = config.build(topology);
  std::size_t gpu_count = 0;
  for (const auto& cfg : configs) {
    if (std::holds_alternative<gpu_memory_space_config>(cfg)) { ++gpu_count; }
  }
  EXPECT_EQ(gpu_count, topology.gpus.size());
}

TEST(reservation_manager_configurator, empty_gpu_ids_falls_back_to_all_topology_gpus)
{
  system_topology_info topology;
  topology.gpus = {{0, 0}, {1, 0}, {2, 1}};

  reservation_manager_configurator config;
  config.set_gpu_ids({});

  const auto configs = config.build(topology);
  std::size_t gpu_count = 0;
  for (const auto& cfg : configs) {
    if (std::holds_alternative<gpu_memory_space_config>(cfg)) { ++gpu_count; }
  }
  EXPECT_EQ(gpu_count, topology.gpus.size());
}
