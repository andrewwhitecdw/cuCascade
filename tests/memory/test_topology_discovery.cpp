/**
 * SPDX-FileCopyrightText: Copyright (c) 2025, NVIDIA CORPORATION & AFFILIATES.
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>

#include <string>

namespace cucascade::memory::detail {
int parse_numa_node_string(std::string const& numa_str);
}  // namespace cucascade::memory::detail

TEST(TopologyDiscovery, ParseNumaNodeStringHandlesValidAndEmpty)
{
  using cucascade::memory::detail::parse_numa_node_string;
  EXPECT_EQ(parse_numa_node_string(""), -1);
  EXPECT_EQ(parse_numa_node_string("0"), 0);
  EXPECT_EQ(parse_numa_node_string("3"), 3);
  EXPECT_EQ(parse_numa_node_string("-1"), -1);
}

TEST(TopologyDiscovery, ParseNumaNodeStringHandlesMalformed)
{
  using cucascade::memory::detail::parse_numa_node_string;
  EXPECT_EQ(parse_numa_node_string("not_a_number"), -1);
  EXPECT_EQ(parse_numa_node_string("    "), -1);
