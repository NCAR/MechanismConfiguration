// Copyright (C) 2023–2026 University Corporation for Atmospheric Research
//                         University of Illinois at Urbana-Champaign
// SPDX-License-Identifier: Apache-2.0

#include "detail/conversions.hpp"
#include "detail/v0/parser.hpp"

#include <gtest/gtest.h>

using namespace mechanism_configuration;

TEST(TernaryChemicalActivationJPL19Config, ParseConfig)
{
  v0::Parser parser;
  const double conv = conversions::MOLES_M3_TO_MOLECULES_CM3;
  for (std::string extension : { ".json", ".yaml" })
  {
    auto parsed = parser.Parse("./v0_unit_configs/ternary_chemical_activation_jpl19/valid/config" + extension);
    ASSERT_TRUE(parsed);
    auto& reactions = parsed.mechanism->reactions.ternary_chemical_activation_jpl19;
    ASSERT_EQ(reactions.size(), 2);

    EXPECT_EQ(reactions[0].reactants.size(), 2);
    EXPECT_EQ(reactions[0].reactants[1].coefficient, 2.0);
    EXPECT_EQ(reactions[0].k0_A, std::pow(conv, 3));
    EXPECT_EQ(reactions[0].kinf_A, std::pow(conv, 2));
    EXPECT_EQ(reactions[0].kint_A, std::pow(conv, 2));
    EXPECT_EQ(reactions[0].k0_D, 298.0);
    EXPECT_EQ(reactions[0].Fc, 0.6);
    EXPECT_EQ(reactions[0].N, 1.0);
    EXPECT_EQ(reactions[0].name, "");
    EXPECT_EQ(reactions[0].gas_phase, "gas");

    EXPECT_EQ(reactions[1].name, "usr_CO_OH");
    EXPECT_DOUBLE_EQ(reactions[1].k0_A, 6.9e-33 * std::pow(conv, 2));
    EXPECT_EQ(reactions[1].k0_B, -2.1);
    EXPECT_EQ(reactions[1].k0_C, 10.1);
    EXPECT_EQ(reactions[1].k0_D, 299.0);
    EXPECT_DOUBLE_EQ(reactions[1].kinf_A, 1.1e-12 * conv);
    EXPECT_EQ(reactions[1].kinf_B, 1.3);
    EXPECT_EQ(reactions[1].kinf_C, 20.2);
    EXPECT_EQ(reactions[1].kinf_D, 297.0);
    EXPECT_DOUBLE_EQ(reactions[1].kint_A, 1.85e-13 * conv);
    EXPECT_EQ(reactions[1].kint_B, 0.5);
    EXPECT_EQ(reactions[1].kint_C, -65.0);
    EXPECT_EQ(reactions[1].kint_D, 300.0);
    EXPECT_EQ(reactions[1].Fc, 0.5);
    EXPECT_EQ(reactions[1].N, 1.2);
  }
}
