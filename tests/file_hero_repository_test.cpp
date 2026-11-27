#include <gtest/gtest.h>
#include <filesystem>
#include <random>
#include <stdexcept>
#include <system_error>
#include "storage/file_hero_repository.hpp"
#include "item/default_catalog.hpp"

using namespace lab3;

class FileHeroRepositoryTest : public testing::Test {
protected:
    std::filesystem::path directory;

    void SetUp() override {
        // создаем свой каталог; уже существующий каталог не используем
        std::random_device random;
        for (int attempt = 0; attempt < 100; ++attempt) {
            auto candidate = std::filesystem::temp_directory_path() /
                ("heroes-test-" + std::to_string(random()));
            if (std::filesystem::create_directory(candidate)) {
                directory = candidate;
                return;
            }
        }
        throw std::runtime_error("Не удалось создать временный каталог");
    }

    void TearDown() override {
        if (!directory.empty()) {
            std::error_code error;
            std::filesystem::remove_all(directory, error);
            EXPECT_FALSE(error) << error.message();
        }
    }
};

TEST_F(FileHeroRepositoryTest, RestoresHeroThroughNewRepository) {
    auto catalog = createDefaultCatalog();
    auto file = directory / "heroes.json";
    FileHeroRepository writer(file, catalog);
    auto kit = HeroClass::WARRIOR.getStarterKit(catalog);
    auto original = std::make_shared<Hero>(Hero::Builder().setName("Артур")
        .setHeroClass(HeroClass::WARRIOR).setStarterKit(*kit)
        .setLevel(2).setExperience(35).setGold(175)
        .setAchievements({&achievements::FIRST_BLOOD}).build());

    writer.save(original);
    auto readerCatalog = createDefaultCatalog();
    FileHeroRepository reader(file, readerCatalog);
    auto restored = reader.findByName("Артур");

    ASSERT_NE(nullptr, restored);
    EXPECT_NE(original.get(), restored.get());
    EXPECT_EQ("Артур", restored->getName());
    EXPECT_EQ(&HeroClass::WARRIOR, &restored->getHeroClass());
    EXPECT_EQ(2, restored->getLevel());
    EXPECT_EQ(35, restored->getExperience());
    EXPECT_EQ(175, restored->getGold());
    EXPECT_EQ(original->getWeapon().getCode(), restored->getWeapon().getCode());
    EXPECT_EQ(original->getArmor().getCode(), restored->getArmor().getCode());
    EXPECT_EQ(std::vector<const Achievement*>{&achievements::FIRST_BLOOD}, restored->getAchievements());
}

TEST_F(FileHeroRepositoryTest, MissingFileMeansEmptyStorage) {
    auto catalog = createDefaultCatalog();
    FileHeroRepository repository(directory / "missing.json", catalog);
    EXPECT_TRUE(repository.findAll().empty());
    EXPECT_EQ(nullptr, repository.findByName("Артур"));
}