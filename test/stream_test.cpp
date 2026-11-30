#include "stream_test.h"

#include <cassert>
#include <string>

#include "stream.h"

void TestStreamStrings() {
  // Empty strings, and strings with a null character.
  {
    dux::OStream ostream;
    ostream.Write(std::string());
    ostream.Write(std::string("a\0b", 3));
    dux::IStream istream(ostream.Data());
    std::string s1 = "not empty";
    std::string s2;
    bool success = true;
    success &= istream.Read(s1);
    success &= istream.Read(s2);
    assert(success);
    assert(s1.empty());
    assert(s2 == std::string("a\0b", 3));
    assert(istream.IsAtEnd());
  }

  // The longest string that can be read.
  {
    std::string longest(31999, 'x');
    dux::OStream ostream;
    ostream.Write(longest);
    ostream.Write(std::string("next"));
    dux::IStream istream(ostream.Data());
    std::string s1;
    std::string s2;
    bool success = true;
    success &= istream.Read(s1);
    success &= istream.Read(s2);
    assert(success);
    assert(s1 == longest);
    assert(s2 == "next");
    assert(istream.IsAtEnd());
  }

  // Longer strings are rejected, and leave the string untouched.
  {
    dux::OStream ostream;
    ostream.Write(std::string(32000, 'x'));
    dux::IStream istream(ostream.Data());
    std::string s = "untouched";
    auto success = istream.Read(s);
    assert(!success);
    assert(s == "untouched");
    assert(!istream.IsAtEnd());
  }

  // A string cut short by the end of the stream.
  {
    dux::OStream ostream;
    ostream.Write(std::string("hello"));
    std::vector<uint8_t> data = ostream.Data();
    data.pop_back();
    dux::IStream istream(data);
    std::string s = "untouched";
    auto success = istream.Read(s);
    assert(!success);
    assert(s == "untouched");
    assert(!istream.IsAtEnd());
  }

  // A size cut short by the end of the stream.
  {
    dux::OStream ostream;
    ostream.Write(static_cast<uint16_t>(5));
    dux::IStream istream(ostream.Data());
    std::string s = "untouched";
    auto success = istream.Read(s);
    assert(!success);
    assert(s == "untouched");
  }
}
