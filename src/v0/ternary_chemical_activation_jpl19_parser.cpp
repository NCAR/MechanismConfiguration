// Copyright (C) 2023–2026 University Corporation for Atmospheric Research
//                         University of Illinois at Urbana-Champaign
// SPDX-License-Identifier: Apache-2.0

#include "detail/constants.hpp"
#include "detail/conversions.hpp"
#include "detail/schema.hpp"
#include "detail/v0/keys.hpp"
#include "detail/v0/parser.hpp"
#include "detail/v0/parser_types.hpp"

namespace mechanism_configuration::v0
{
  Errors TernaryChemicalActivationJPL19Parser(Mechanism& mechanism, const YAML::Node& object)
  {
    Errors errors;

    std::vector<std::string_view> required = { keys::TYPE, keys::REACTANTS, keys::PRODUCTS };
    std::vector<std::string_view> optional = { keys::K0_A,   keys::K0_B,   keys::K0_C,   keys::K0_D,   keys::KINF_A,
                                               keys::KINF_B, keys::KINF_C, keys::KINF_D, keys::KINT_A, keys::KINT_B,
                                               keys::KINT_C, keys::KINT_D, keys::FC,     keys::N,      keys::MUSICA_NAME };

    auto validate = CheckSchema(object, required, optional);
    errors.insert(errors.end(), validate.begin(), validate.end());
    if (!validate.empty())
      return errors;

    types::TernaryChemicalActivationJPL19 parameters;

    auto parse_error = ParseReactants(object[keys::REACTANTS], parameters.reactants);
    errors.insert(errors.end(), parse_error.begin(), parse_error.end());
    parse_error = ParseProducts(object[keys::PRODUCTS], parameters.products);
    errors.insert(errors.end(), parse_error.begin(), parse_error.end());

    auto read = [&](std::string_view key, double& value)
    {
      if (object[key])
        value = object[key].as<double>();
    };
    read(keys::K0_A, parameters.k0_A);
    read(keys::K0_B, parameters.k0_B);
    read(keys::K0_C, parameters.k0_C);
    read(keys::K0_D, parameters.k0_D);
    read(keys::KINF_A, parameters.kinf_A);
    read(keys::KINF_B, parameters.kinf_B);
    read(keys::KINF_C, parameters.kinf_C);
    read(keys::KINF_D, parameters.kinf_D);
    read(keys::KINT_A, parameters.kint_A);
    read(keys::KINT_B, parameters.kint_B);
    read(keys::KINT_C, parameters.kint_C);
    read(keys::KINT_D, parameters.kint_D);
    read(keys::FC, parameters.Fc);
    read(keys::N, parameters.N);

    // k0 includes [M]; kinf and kint have the order of the reaction without [M]
    int total_moles = 0;
    for (const auto& reactant : parameters.reactants)
      total_moles += reactant.coefficient;
    parameters.k0_A *= std::pow(conversions::MOLES_M3_TO_MOLECULES_CM3, total_moles);
    parameters.kinf_A *= std::pow(conversions::MOLES_M3_TO_MOLECULES_CM3, total_moles - 1);
    parameters.kint_A *= std::pow(conversions::MOLES_M3_TO_MOLECULES_CM3, total_moles - 1);

    if (object[keys::MUSICA_NAME])
      parameters.name = object[keys::MUSICA_NAME].as<std::string>();

    mechanism.reactions.ternary_chemical_activation_jpl19.push_back(parameters);
    return errors;
  }
}  // namespace mechanism_configuration::v0
