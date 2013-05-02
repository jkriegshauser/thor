#include "test_common.h"
#include "../embedded_hash_multimap.h"

#include <string>

using namespace soetl;

namespace soetl
{
    template <> struct hash<std::string>
    {
        soetl::size_type operator () (const std::string& key) const
        {
            return soetl::__hashstring(key.c_str());
        }
    };
}

template <class Key, class T, embedded_hash_multimap_link<Key, T> T::*LINK> void test_emmap()
{
    typedef embedded_hash_multimap<Key, T, LINK> map;

    {
        map m;
        EXPECT_TRUE(m.empty());
        EXPECT_TRUE(m.size() == 0);
        EXPECT_TRUE(m.begin() == m.end());

        T* entry = new T;
        m.insert("Hello", entry);
        EXPECT_TRUE(m.find("Hello").m_node == entry);
        m.delete_all();
    }
}

struct MyMultimapTest
{
private:
    char c[100];
public:
    embedded_hash_multimap_link<std::string, MyMultimapTest> link;
};

TEST(test_emmap, test_emmap)
{
    test_emmap<std::string, MyMultimapTest, &MyMultimapTest::link>();
}