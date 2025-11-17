//Copyright (c) 2006-2009 Emil Dotchevski and Reverge Studios, Inc.

//Distributed under the Boost Software License, Version 1.0. (See accompanying
//file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

#include <boost/config.hpp>

#if defined( BOOST_NO_EXCEPTIONS )
#   error This program requires exception handling.
#endif

#include <boost/describe.hpp>
#include <boost/json/src.hpp>

#include <boost/exception/diagnostic_information.hpp>
#include <boost/exception/info.hpp>
#include <boost/detail/lightweight_test.hpp>
#include <boost/detail/workaround.hpp>

#if BOOST_WORKAROUND(BOOST_CODEGEARC, BOOST_TESTED_AT(0x610))
struct test_tag1 {};
struct test_tag2 {};
#endif

typedef boost::error_info<struct test_tag1,int> tagged_int1;
typedef boost::error_info<struct test_tag2,int> tagged_int2;

namespace json = boost::json;

struct
user_data
    {
    int line;
    int column;
    };


BOOST_DESCRIBE_STRUCT(user_data, (), (line, column));

typedef boost::error_info<struct test_tag3,user_data> tagged_user3;

void
tag_invoke( const json::value_from_tag&, json::value& jv, const std::type_info* const& ti )
{
    jv = { ti->name() };
}

struct
error1:
    std::exception,
    boost::exception
    {
    char const *
    what() const BOOST_NOEXCEPT_OR_NOTHROW
        {
        return "error1";
        }
    };

struct
error2:
    boost::exception
    {
    };

namespace
boost
    {
    struct
    error_info_json_visitor : exception_detail::error_info_visitor
        {
        void operator()(std::string const & name, json::value const & val) override {
            value[name] = val;
        }

        json::object value;
        };
    }

int
main()
    {
    using namespace boost;
    try
        {
        error1 x; x << tagged_int1(2) << tagged_int2(42) << tagged_user3({2, 42});
        BOOST_TEST(x.what()==std::string("error1"));
        throw x;
        }
    catch(
    error1 & x )
        {
        error_info_json_visitor v;
        boost::diagnostic_information(x, v);

        std::cout << v.value << std::endl;

        BOOST_TEST(v.value["type"] == "error1");
        BOOST_TEST(v.value["what"] == "error1");
        BOOST_TEST(v.value["test_tag1*"] == 2);
        BOOST_TEST(v.value["test_tag2*"] == 42);
        json::object expected = {{"line", 2}, {"column", 42}};
        BOOST_TEST(v.value["test_tag3*"] == expected);
        }
      return boost::report_errors();
    }
