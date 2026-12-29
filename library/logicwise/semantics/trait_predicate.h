// Logicwise
// Copyright (c) 2026 Frog Singing (@frog-singing)
// SPDX-License-Identifier: MIT

#pragma once
#include <logicwise/external_detail/exosuit.h>


//逻辑导向::细节
namespace logicwise::detail
{
    //语义 semantics================================================================================

	struct trait_predicate_solver_with_value
	{
		template<typename TraitInstance>
		constexpr bool operator()() const { return bool{ TraitInstance::value }; }
	};

	struct trait_predicate_solver_with_construction
	{
		template<typename TraitInstance>
		constexpr bool operator()() const { return bool{ TraitInstance{} }; }
	};

	//此处 predicate 泛指所有谓词，不限制为一元谓词
    template<typename TraitCertificate>
	inline constexpr auto trait_predicate_solver = []{

		if constexpr		( requires { bool{ TraitCertificate::value		};	}	)
							{ return trait_predicate_solver_with_value{};			}

		else if constexpr	( requires { bool{ TraitCertificate{}			};	}	)
		                    { return trait_predicate_solver_with_construction{};	}

		else
		{
			static_assert(typewise::error_context<TraitCertificate>,
				"[logicwise] Error: Unsupported trait predicate!\n"
				"Certificate must provide '::value' or be convertible to bool via construction.");

			return false;
		}
	}();

}
