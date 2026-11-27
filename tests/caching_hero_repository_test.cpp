#include <gmock/gmock.h>
#include <memory>
#include "storage/caching_hero_repository.hpp"
#include "item/default_catalog.hpp"

using namespace lab3;
using testing::Return;
using testing::StrictMock;

class MockHeroRepository : public HeroRepository {
public:
    MOCK_METHOD(std::shared_ptr<Hero>, findByName, (const std::string& name), (override));
    MOCK_METHOD(std::vector<std::shared_ptr<Hero>>, findAll, (), (override));
    MOCK_METHOD(void, save, (const std::shared_ptr<Hero>& hero), (override));
};

static std::shared_ptr<Hero> warrior(const std::string& name) {
    auto catalog = createDefaultCatalog();
    auto kit = HeroClass::WARRIOR.getStarterKit(catalog);
    return std::make_shared<Hero>(Hero::Builder().setName(name)
        .setHeroClass(HeroClass::WARRIOR).setStarterKit(*kit).build());
}

TEST(CachingHeroRepositoryTest, LoadsLazily) {
    auto storage = std::make_unique<StrictMock<MockHeroRepository>>();
    CachingHeroRepository cache(std::move(storage));
    // StrictMock считает любой незаданный вызов ошибкой
}

TEST(CachingHeroRepositoryTest, ReadsStorageOnlyOnce) {
    auto storage = std::make_unique<StrictMock<MockHeroRepository>>();
    auto hero = warrior("Артур");
    EXPECT_CALL(*storage, findAll()).Times(1)
        .WillOnce(Return(std::vector<std::shared_ptr<Hero>>{hero}));
    CachingHeroRepository cache(std::move(storage));

    auto first = cache.findByName("Артур");
    auto second = cache.findByName("Артур");

    EXPECT_EQ(hero.get(), first.get());
    EXPECT_EQ(first.get(), second.get());
}

TEST(CachingHeroRepositoryTest, CachesEmptyStorage) {
    auto storage = std::make_unique<StrictMock<MockHeroRepository>>();
    EXPECT_CALL(*storage, findAll()).Times(1)
        .WillOnce(Return(std::vector<std::shared_ptr<Hero>>{}));
    CachingHeroRepository cache(std::move(storage));
    EXPECT_EQ(nullptr, cache.findByName("Никто"));
    EXPECT_EQ(nullptr, cache.findByName("Никто"));
}

TEST(CachingHeroRepositoryTest, SavesToStorageAndUpdatesCache) {
    auto storage = std::make_unique<StrictMock<MockHeroRepository>>();
    auto oldHero = warrior("Артур");
    auto updated = warrior("Артур");
    updated->addGold(100);
    EXPECT_CALL(*storage, findAll()).Times(1)
        .WillOnce(Return(std::vector<std::shared_ptr<Hero>>{oldHero}));
    EXPECT_CALL(*storage, save(updated)).Times(1);
    CachingHeroRepository cache(std::move(storage));
    ASSERT_EQ(oldHero.get(), cache.findByName("Артур").get());

    cache.save(updated);

    EXPECT_EQ(updated.get(), cache.findByName("Артур").get());
}