// Copyright (C) 2023–2026 University Corporation for Atmospheric Research
//                         University of Illinois at Urbana-Champaign
// SPDX-License-Identifier: Apache-2.0

#include "detail/constants.hpp"
#include "detail/v0/parser.hpp"
#include "utils/print.hpp"

#include <gtest/gtest.h>

using namespace mechanism_configuration;

TEST(UserDefinedConfig, DetectsInvalidConfig)
{
  v0::Parser parser;
  std::vector<std::string> extensions = { ".json", ".yaml" };
  for (auto& extension : extensions)
  {
    std::string file = "./v0_unit_configs/user_defined/missing_reactants/config" + extension;
    auto parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::RequiredKeyNotFound);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }

    file = "./v0_unit_configs/user_defined/missing_products/config" + extension;
    parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::RequiredKeyNotFound);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }

    file = "./v0_unit_configs/user_defined/missing_MUSICA_name/config" + extension;
    parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::RequiredKeyNotFound);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }
  }
}

TEST(UserDefinedConfig, ParseConfig)
{
  v0::Parser parser;
  std::vector<std::string> extensions = { ".json", ".yaml" };

  for (auto& extension : extensions)
  {
    std::string file = "./v0_unit_configs/user_defined/valid/config" + extension;
    auto parsed = parser.Parse(file);
    EXPECT_TRUE(parsed);
    Mechanism mechanism = *parsed.mechanism;

    auto& process_vector = mechanism.reactions.user_defined;
    EXPECT_EQ(process_vector.size(), 2);

    std::cout << "file: " << file << std::endl;

    // first reaction
    {
      ASSERT_EQ(process_vector[0].unknown_properties.size(), 1);
      const auto& comment = process_vector[0].unknown_properties.at("__my comment");
      ASSERT_TRUE(comment.IsObject());
      EXPECT_EQ(comment.AsObject().at("k0_A").AsDouble(), 6.9e-33);
      EXPECT_EQ(process_vector[1].unknown_properties.size(), 0);
      EXPECT_EQ(process_vector[0].reactants.size(), 2);
      EXPECT_EQ(process_vector[0].reactants[0].name, "foo");
      EXPECT_EQ(process_vector[0].reactants[0].coefficient, 1.0);
      EXPECT_EQ(process_vector[0].reactants[1].name, "bar");
      EXPECT_EQ(process_vector[0].reactants[1].coefficient, 2.0);
      EXPECT_EQ(process_vector[0].products.size(), 2);
      EXPECT_EQ(process_vector[0].products[0].name, "baz");
      EXPECT_EQ(process_vector[0].products[0].coefficient, 1.4);
      EXPECT_EQ(process_vector[0].products[1].name, "foo");
      EXPECT_EQ(process_vector[0].products[1].coefficient, 1.0);
      EXPECT_EQ(process_vector[0].name, "foo");
      EXPECT_EQ(process_vector[0].scaling_factor, 1.0);
    }

    // second reaction
    {
      EXPECT_EQ(process_vector[1].reactants.size(), 1);
      EXPECT_EQ(process_vector[1].reactants[0].name, "foo");
      EXPECT_EQ(process_vector[1].reactants[0].coefficient, 2.0);
      EXPECT_EQ(process_vector[1].products.size(), 1);
      EXPECT_EQ(process_vector[1].products[0].name, "bar");
      EXPECT_EQ(process_vector[1].products[0].coefficient, 1.0);
      EXPECT_EQ(process_vector[1].name, "bar");
      EXPECT_EQ(process_vector[1].scaling_factor, 2.5);
    }
  }
}

TEST(UserDefinedConfig, DetectsNonstandardKeys)
{
  v0::Parser parser;
  std::vector<std::string> extensions = { ".json", ".yaml" };
  for (auto& extension : extensions)
  {
    std::string file = "./v0_unit_configs/user_defined/contains_nonstandard_key/config" + extension;
    auto parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::InvalidKey);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }
  }
}

TEST(UserDefinedConfig, DetectsNonstandardProductCoefficient)
{
  v0::Parser parser;
  std::vector<std::string> extensions = { ".json", ".yaml" };
  for (auto& extension : extensions)
  {
    std::string file = "./v0_unit_configs/user_defined/nonstandard_product_coef/config" + extension;
    auto parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::InvalidKey);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }
  }
}

TEST(UserDefinedConfig, DetectsNonstandardReactantCoefficient)
{
  v0::Parser parser;
  std::vector<std::string> extensions = { ".json", ".yaml" };
  for (auto& extension : extensions)
  {
    std::string file = "./v0_unit_configs/user_defined/nonstandard_reactant_coef/config" + extension;
    auto parsed = parser.Parse(file);
    EXPECT_FALSE(parsed);
    EXPECT_EQ(parsed.errors.size(), 1);
    EXPECT_EQ(parsed.errors[0].code, ErrorCode::InvalidKey);
    for (auto& error : parsed.errors)
    {
      std::cout << error.message << " " << ErrorCodeToString(error.code) << std::endl;
    }
  }
}
