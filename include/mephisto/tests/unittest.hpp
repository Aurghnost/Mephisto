#ifndef _UNITTEST_H_INCLUDED
#define _UNITTEST_H_INCLUDED

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <fcntl.h>
#include <unistd.h>

#include <vector>
#include <iostream>

#include <source_location>
#include "safe.hpp"

namespace mephisto {

	/**
	* ce qu'on attends d'un framework d'unittesting :
	* - enregistrer des procedures void -> void
	* - executer ces procédures 
	* - conserver pour chaque procédure un contexte de test :
	*   + nombre d'assertions 
	*   + nom de fichier et numéro de ligne de la première assertion échouée
	*/
	class Unittest;
	typedef void(*test_proc_t)(Unittest&);

	class Unittest {
		public:

			Unittest();
			~Unittest();

			struct AssertContext {
				AssertContext(bool success);
				AssertContext(bool success, std::source_location sl);
				bool success;
				std::source_location sl;
			};

			struct TestContext {
				TestContext(const char * name, test_proc_t t);

				const char * testname;
				test_proc_t test;
				std::vector<AssertContext> asserts_context;

			};

			void add_test(const char * testname, test_proc_t t);
			void assert(bool expr, std::source_location sl = std::source_location::current());
			void assert_fail(bool expr, std::source_location sl = std::source_location::current());

			template <typename T>
			void assert_is_equal(T e1, T e2, std::source_location sl = std::source_location::current()) {
				assert(e1 == e2, sl);
			}

			void display(TestContext tc);
			void run();
		private:
			unsigned _test_index;
			std::vector<TestContext> _tests;
	};
	
	std::ostream &operator<<(std::ostream &out, const Unittest::TestContext &tc);
}

#endif
