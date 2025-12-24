#include <gtest/gtest.h>
#include "GameLogic.h"


TEST(GameTest, InitialLives) {
    Game game; 
}


TEST(GameTest, ConstantsCheck) {
    EXPECT_EQ(TILE, 40);
    EXPECT_EQ(WIDTH, 13 * 40 + (40 * 2));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    
    std::cout << "\nPress Enter to close..." << std::endl;
    std::cin.get(); 
    
    return result;
}