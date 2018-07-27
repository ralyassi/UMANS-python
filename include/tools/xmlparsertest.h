//========================================================================
/*!
  @file		xmlparsertest.h
  @class	XMLParserTest
  @date    	29/6/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#ifndef _XMLPARSER_TEST_H
#define _XMLPARSER_TEST_H

#include <assert.h>
#include <boost/timer.hpp>
#include "xmlparser.h"


class XMLParserTest
{
public:
    static void test(const std::string &filename);
};

#endif // XMLPARSERTEST_H
